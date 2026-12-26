/**********************************************************************************
 * Test with both USE_MUTEX 0 and 1
 * 0 - low and medium will run ahead of high
 * 1 - priority of low is boosted, meadium will run after high
 **********************************************************************************/
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

#define USE_MUTEX 1 // 0 = binary semaphore as lock (no inheritance), 1 = real mutex

SemaphoreHandle_t Lock;
TaskHandle_t LowHandle; 

//perform some cpu heavy task
static void busyWaitMs(uint32_t ms)
{
    TickType_t start = xTaskGetTickCount();
    while ((xTaskGetTickCount() - start) < pdMS_TO_TICKS(ms))
    {
    }
}

void Low(void *param)
{  
    // lowest priority but starts executing first as other higher priority tasks are BLOCKED                                       
    xSemaphoreTake(Lock, portMAX_DELAY); 
    Serial.println("LOW took the mutex");
    busyWaitMs(300); // cpu heavy work call while holding mutex
    Serial.print("LOW priority:");
    Serial.println(uxTaskPriorityGet(NULL));

    xSemaphoreGive(Lock);
    vTaskDelete(NULL); 
}

void Medium(void *param)
{                                   
    vTaskDelay(pdMS_TO_TICKS(100)); 
    Serial.print("MEDIUM: started at tick ");
    Serial.println(xTaskGetTickCount());
    busyWaitMs(1000); // call of cpu heavy task
    Serial.print("MEDIUM: finished at tick ");
    Serial.println(xTaskGetTickCount());
    vTaskDelete(NULL);
}

void High(void *param)
{                                  
    vTaskDelay(pdMS_TO_TICKS(50)); 
    Serial.println("HIGH: waiting for the lock");

    TickType_t before = xTaskGetTickCount();
    xSemaphoreTake(Lock, portMAX_DELAY); // blocks here
    TickType_t waited = xTaskGetTickCount() - before;

    Serial.print("HIGH: got mutex after waiting (ticks) = ");
    Serial.println(waited);
    Serial.print("HIGH: LOW's priority is now = ");
    Serial.println(uxTaskPriorityGet(LowHandle));

    xSemaphoreGive(Lock);
    vTaskDelete(NULL);
}

void setup()
{
    Serial.begin(115200);
  BaseType_t LowT,MediumT,HighT;

#if USE_MUTEX
    Lock = xSemaphoreCreateMutex(); // owner tracking + priority inheritance
#else
    Lock = xSemaphoreCreateBinary(); // starts EMPTY, so give once to make it available
    xSemaphoreGive(xLock);
#endif
    if (Lock == NULL)
    {
        while (1)
        {
        }
    }

  LowT = xTaskCreate(Low,"Low",configMINIMAL_STACK_SIZE,NULL,1,&LowHandle);
  MediumT = xTaskCreate(Medium,"Medium",configMINIMAL_STACK_SIZE,NULL,2,NULL);
  HighT = xTaskCreate(High,"High",configMINIMAL_STACK_SIZE,NULL,3,NULL);
  if((LowT == pdFAIL) || (MediumT == pdFAIL) || (HighT == pdFAIL))
  {
    Serial.println("Task creation failed");
    while(1) {}
  }
    vTaskStartScheduler();
}

void loop()
{ 
  //never reaches
}