# FreeRTOS_STM32Nucleo C031C6

## FreeRTOS DataTypes

- **TickType_t:** to represent tick count
- **BaseType_t:**
- **TaskHandle_t:**
- **QueueHandle_t**

## FreeRTOS APIs

- **xTaskCreate:** To Create task
  - xTaskCreate(taskFunction, taskName, stackDepth, arguement, priority, taskHandle);
- **vTaskStartScheduler:** to start scheduler
- **vTaskDelay:** Delay
  - This is not same as busy wait.
  - The task goes into BLOCKED state and no longer needs CPU until it becomes ready again. The CPU can continue executing other tasks
  - vTaskDelay(pdMS_TO_TICKS(1000)); -> This means the currently running task should block for about 1000 ms.
  - vTaskDelay(1000); -> does not necessarily mean 1000 milliseconds. The argument is in RTOS ticks. pdMS_TO_TICKS(1000): converts milliseconds → FreeRTOS ticks.
- **vTaskDelayUntil:** Delay
  - This gives absolute delay
  - It calculate the delay period from last known wake up time rather than from where it is called.
- **xTaskGetTickCount():** Returns the current value of FreeRTOS's master tick counter
- **pcGetTaskName():** Returns the name of current running task
  - If NULL is passed, it will consider the calling task
- **xQueueCreate:** Create Queue
- **xQueueSend:** Send to queue
- **xQueueRecieve:** Receive from queue
- **xTaskNotifyGive**: To send notification
- **ulTaskNotifyTake:** To get notified
- **xTaskNotify:** To send a 32 bit value
- **xTaskNotifyWait:** To recieve value
- **xSemaphoreTake:** To take semaphore
- **xSemaphoreGive:** To give semaphore
- **xSemaphoreGiveFromISR:** To give from ISR
- **xSemaphoreCreateBinary:** To create binary semaphore
- **xSemaphoreCreateCounting:** To create counting semaphore
- **uxSemaphoreGetCount:** To get semaphore count

## Programes

### 1. Create Tasks

**Wokwi Wiring** None

#### Learnings

- xCreateTask returns BaseType_t. Check return value to ensure task is successfully created. If return == pdPASS -> taks creation successful
- If any task creation fails, the software should not preceed -> add a while(1)
- If priorities of both tasks are same, then scheduler chooses one task from the ready list of priority.
- Initially, the task that was inserted first into that ready list typically runs first.
- By default it is preemptive scheduling, if if time slicing (configUSE_TIME_SLICING = 1) is enabled, equal-priority tasks will share CPU time round-robin.
- Both tasks used Serial.println which could cause resource utilization issues.

### 2. Create Tasks

#### Wokwi Wiring

None. Internal LED is connected to PA5 which is D13

### 3. HeartBeat Tasks

#### Learning

- xTaskGetTickCount() - API that returns current tick value
- xTaskGetTickCount() / configTICK_RATE_HZ -> converts raw ticks to seconds

### 4. Counter Queue

#### Learning

- Declare queue handle as a global as even tasks talking to the queue need the same queue handle to refer to it.
- Always check API return values

### 5. Counter Queue Full

#### Learning

- Add delay and move producer task into blocking when queue is full. Printing queue over 1000 times per second is unwanted waste of CPU cycles.

### 6. Multiple Producer Queue

#### Learning

- Multiple producers can produce to same queue without needing a mutex.
- In this particular program, the scheduler execution of tasks seems random as all of the tasks have same priority, change priority levels for further tests.

### 9. Task Notifcation

#### Learning

- Pass task handle of the task you want to notify to.

### 11. Task Notification Counter

#### Test

- Test with both parameters
  - pdFALSE -> decurements counter of notifcation
  - pdTRUE -> resets count to 0
    in notification task API
- Test for processing notifications one after the other before entering delay
  - Sender priority > reveiver priority
  - In this test, the receiver polls every 2 seconds when no notifications are available. It does not immediately wake when a notification arrives.
  - Normally we'd prefer the receiver to block on the notification itself.
- Test for blocking indefinitely instead of polling every 2 seconds when no notification is present.
  - Remove 2000ms delay
  - use portMAX_DELAY for indefinite blocking
  - Notification count is always 1 as as soon as a notification arrives, it is processed and then as no notification is present, receiver enters into blocking until next notification arrives.

### 12. Task Notification Send Value

#### Learning

- Task Notifcation along with notifying can also send a 32 bit value
- API: xTaskNotify and xTaskNotifyWait
- **eSetValueWithOverwrite:** It means the new value replaces the previous notification value, even if the previous notification is still pending
- **eSetValueWithoutOverwrite:** Does not notify a task if the previous notification was anot addressed.
  - allows a value to be written only when the receiver has no pending notification.
  - ReceiverTask being delayed doesn't automatically cause the send to fail. Sending fails because an earlier notification is still pending.

### 13. Task Notification Set Bits

#### Learning

- **eSetBits:** Sets bits while notifying. It lets a notification represent multiple events.
- Second parameter in the xTaskNotifyWait -> bit to be cleared
- Don't use |= to set bits/alternate as combines bits with the existing value
- Use & to check if bit is set

### 14. Binary Semaphore

#### Test

- Add delay to the process task to simulate semaphore give failing

### 15. Binary Semaphore with ISR

#### Learning

**Why we need to clear any pending semaphore requests?**
Timeline of execution

1. Button is pressed and ISR runs; semaphore given
2. Semaphore taken, software enters 30ms debounce timer. Task is blocked.

- First debounce edge - semaphore is given
- All subsequent deboucne edges - semaphore give fails as previously given semaphore is not taken yet (available = 1)

3. This pending semaphore is taken again by the task, and returns TRUE. It enters into the while loop and does nothing
4. As it does not wait for another semaphore, attempting to take one fails and it returns FALSE, exiting the while loop.
5. Button state is re-checked for its state and execution continues.

### 16. Counting Semaphore

#### Learning

- use uxSemaphoreGetCount to get semaphore count.
- ran into resource sharing issue for Serial printing. Process task became ready while sensor task was printing and preempted it.
