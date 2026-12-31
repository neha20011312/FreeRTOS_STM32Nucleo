#include "FreeRTOS.h"
#include "task.h"
#include "timers.h" 

TimerHandle_t DynamicTimer;

void DynTimerCallback(TimerHandle_t DynamicTimer)
{
  Serial.print("Timer fired: ");
  Serial.println(xTaskGetTickCount());
}

void RecordChange(BaseType_t PeriodChange)
{
  if(PeriodChange == pdPASS)
  {
    Serial.println("Timer period changed");
  }
  else
  {
    Serial.println("Timer period change failed");
  }
}

void PeriodChange (void *param)
{
  BaseType_t PeriodChange;

  vTaskDelay(pdMS_TO_TICKS(5000));
  PeriodChange = xTimerChangePeriod(DynamicTimer,pdMS_TO_TICKS(2000),0);
  RecordChange(PeriodChange);
  vTaskDelay(pdMS_TO_TICKS(6000));
  PeriodChange = xTimerChangePeriod(DynamicTimer,pdMS_TO_TICKS(500),0);
  RecordChange(PeriodChange);
  vTaskDelete(NULL);
}
void setup() {
    Serial.begin(115200);

    BaseType_t DynTimer, PeriodChangeTask;

    DynamicTimer  = xTimerCreate("DynamicPeriodChange",  pdMS_TO_TICKS(1000), pdTRUE, NULL, DynTimerCallback);

    if (DynamicTimer == NULL) {
      Serial.println("Timer creation failed");
      while (1) {}
    }

    DynTimer = xTimerStart(DynamicTimer, 0);
    if(DynTimer == pdFAIL)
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
