#include "FreeRTOS.h"
#include "task.h"
#include "timers.h" 

TimerHandle_t HBTimerHandle;

void HBTimerCallback(TimerHandle_t HBTimerHandle)
{
  Serial.print("Heartbeat: ");
  Serial.print(xTaskGetTickCount()/configTICK_RATE_HZ);
  Serial.println("s");
}

void PeriodChange (void *param)
{
  vTaskDelay(pdMS_TO_TICKS(4000));
  if(xTimerStop(HBTimerHandle,0) == pdPASS)
  {
    Serial.print("Timer Stopped: ");
    Serial.print(xTaskGetTickCount()/configTICK_RATE_HZ);
    Serial.println("s");
  }
  else 
  Serial.println("Timer stop failed");

  vTaskDelay(pdMS_TO_TICKS(3000));
  if(xTimerStart(HBTimerHandle,0) == pdPASS)
  {
    Serial.print("Timer Restarted: ");
    Serial.print(xTaskGetTickCount()/configTICK_RATE_HZ);
    Serial.println("s");
  }
  else 
  Serial.println("Timer restart failed");

  vTaskDelete(NULL);
}
void setup() {
    Serial.begin(115200);

    BaseType_t HBTimerStart, PeriodChangeTask;

    HBTimerHandle  = xTimerCreate("HeartBeatTimer",  pdMS_TO_TICKS(1000), pdTRUE, NULL, HBTimerCallback);

    if (HBTimerHandle == NULL) {
      Serial.println("Timer creation failed");
      while (1) {}
    }

    HBTimerStart = xTimerStart(HBTimerHandle, 0);
    if(HBTimerStart == pdFAIL)
    {
      Serial.println("Timer start failed");
      while(1) {}
    }

    PeriodChangeTask = xTaskCreate(PeriodChange, "PeriodChange", configMINIMAL_STACK_SIZE, NULL,2,NULL);
    if(PeriodChangeTask == pdFAIL)
    {
      Serial.println("Task creation failed");
      while(1) {}
    }
    vTaskStartScheduler();
}

void loop() {
  // never reaches
}
