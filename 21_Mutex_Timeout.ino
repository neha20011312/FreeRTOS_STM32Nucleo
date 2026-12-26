#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

SemaphoreHandle_t TimerMutex;

void TaskA (void *param)
{
  while(1)
  {
    xSemaphoreTake(TimerMutex,portMAX_DELAY);
    Serial.println("TaskA acquired mutex");
    vTaskDelay(pdMS_TO_TICKS(2000));
    xSemaphoreGive(TimerMutex);
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void TaskB (void *param)
{
  while(1) 
  {
    if(xSemaphoreTake(TimerMutex, pdMS_TO_TICKS(500)))
    {
      Serial.println("TaskB acquired mutex");
      xSemaphoreGive(TimerMutex);
    }
    else 
    Serial.println("TaskB mutex timeout");
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void setup()
{
  Serial.begin(115200);
  BaseType_t Task_A,Task_B;

  TimerMutex = xSemaphoreCreateMutex();
  if(TimerMutex == NULL)
  {
    Serial.println("Mutex creation failed");
    while(1) {}
  }

  Task_A = xTaskCreate(TaskA,"TaskA",configMINIMAL_STACK_SIZE,NULL,2,NULL);
  Task_B = xTaskCreate(TaskB,"TaskB",configMINIMAL_STACK_SIZE,NULL,3,NULL);
  if((Task_A == pdFAIL) || (Task_B == pdFAIL))
  {
    Serial.println("Task creation failed");
    while(1) {}
  }

  vTaskStartScheduler();
}

void loop()
{
  // never reaches
}
