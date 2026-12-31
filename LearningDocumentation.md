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
- **xSemaphoreCreateMutex:** To create mutex
- **uxTaskPriorityGet:** To get priority of task
- **xTimerCreate:** To create timer
- **xTimerStart:** To start timer and it in deamon task
- **xTimerIsTimerActive:** To check timer active status
- **xTimerStop:** To stop timer
- **xTimerChangePeriod:** To change timer period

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

### 18. Mutex print

#### Learning

- Keep critical session short - there should be no delay before giving mutex, else there is a possibility that other task will be delayed

#### Testing

**To see resouce misuse**

1.  **Remove mutex amd set equal priorities for both tasks**

- We may still see a clean output because after printing is there a delay, at that time task A goes into blocking and Task b will be executed and vice versa

2. **Remove delay**

- You would observe partial/interleaved outputs

### 19. Mutex Counter 1

#### Learning

- vTaskDelete(NULL) - to delete a task; pass NULL to delete itself(that task that calls this API); pass a task handle to delete another task
- Why volatile is used
  - It tells the compiler that the variable's value can change outside the current execution flow.
  - Without volatile, the compiler may optimize repeated reads under assumptions that don't account for another task updating the variable.
  - For polling, volatile is useful because one task writes the flag and another task reads it.
- taskYIELD() - It is a FreeRTOS API that requests the scheduler to perform a context switch.
  - If 2 tasks have same priority, and Task A is executing and called taskYIELD(), scheduler can select Task B as A gives up CPU and B has equal priority.
- Delete task only after releasing mutex, else other tasks waiting for the mutex can never get it.
- In resource protected version: even though we have taskYIELD() inside the protected section, the other task cannot modify sharedCounter without first acquiring the same mutex. That's why no increments should be lost.

#### Testing

**To see resource misuse**

1. **No mutex and delay**

- We may still see the output as 2000, it's possible that Counter1 completed all 1000 increments before Counter2 executed, or that their execution didn't overlap in a way that lost updates.
- This does not mean the variable is protected

2. **Delibratly creating a race condition**

- Replace sharedCounter++ with
  uint16_t temp = sharedCounter;
  taskYIELD();
  temp++;
  sharedCounter = temp;
- Output: 1000 and not 2000
  - Initially: sharedCounter = 0
  - Step 1: Counter1 executes
    - uint16_t temp = sharedCounter;
    - Counter1 reads: temp1 = 0
    - Then: taskYIELD();
  - The scheduler switches to Counter2.
  - Step 2: Counter2 executes
    - uint16_t temp = sharedCounter;
    - Counter2 also reads: temp2 = 0
    - Because Counter1 hasn't updated sharedCounter yet.
    - Counter2 calls: taskYIELD();
  - The scheduler switches back to Counter1.
  - Step 3: Counter1 resumes
    - temp++;
    - sharedCounter = temp;
    - So: temp1 = 1 and sharedCounter = 1
  - Step 4: Counter2 resumes
    - Counter2 still has: temp2 = 0
    - It executes: temp++;
    - sharedCounter = temp;
    - So: temp2 = 1 and sharedCounter = 1
- Both tasks incremented, but the shared counter increased only once. This is a lost update.
- Seeing 1000 everytime is not garunteed, it depends on the scheduler
- This is because increment is not at an atomic operation, it involves read increment and write.

### 22. Mutex Priority Inversion

#### Learning

- The high and medium tasks purpously have delays in the starting to let low the the mutex
- low and medium purpously perform cpu heavy tasks
- Low performs cpu heavy tasks while holding the mutex forcing the priority of it to be raised from 1 to 3 to avoid medium execution before high
- uxTaskPriorityGet() - returns priotiy of the task
  - pass NULL for current task
  - pass respective task handle for other tasks

### 24. Mutex Shared Resource Protection

#### Learnings

- Both tasks execute the same function code, but each task receives a different param.
  - So: PrintA prints the A message. PrintB prints the B message.
  - **One function, two independent task instances.**
- FreeRTOS creates two separate TCBs, even though both tasks execute the same function.
  - two independent task instances, each task has its own TCB and stack, even though both execute the same function.

### 25. Software timers - auto reload print

#### Learnings

- FreeRTOS software timers are managed by a special task called the Timer Service Task, also known as the daemon task.
- Before starting scheduler
  - FreeRTOS places a start command into the timer command queue.
  - The timer service task hasn't started executing yet. When the scheduler starts, the timer service task processes the command.
  - Auto-reload timer begins operating.
- If xTimerStart() returns pdPASS -> The timer start command was successfully placed in the timer command queue. It does not guarantee that the timer service task has already processed that command.
- Second parameter in xTimerStart specifies how long the calling task can wait if the timer command queue is full.
  - if 0 -> Return immediately if the command cannot be queued. No waiting

### 27. Software timers - one shot reset

#### Learnings

- xTimerReset() re-starts a timer that was previously created using the xTimerCreate().
- If the timer had already been started and was already in the active state, then xTimerReset()
  will cause the timer to re-evaluate its expiry time so that it is relative to when xTimerReset() was called.
- If the timer was in the dormant state then xTimerReset() has equivalent functionality to the xTimerStart().

### 28. Software Timers ISR

#### Learnings

- **volatile** is used because pressTime is set in ISR and read in callback. The value is changed by an enternal interrupt, we don't want compailer to optimize the code
- **static** is used because we want the value to be retained across function calls.

#### Test

- Add delay to the uptime callback function.
  - This makes the callback function to remain blocked.
  - A button press during that time still drops its note in the deamon queue, but it is not read until the callback returns.
  - When the callback returns and deamon is finally free, it processes the waiting note, so the LED flash occurs late.
