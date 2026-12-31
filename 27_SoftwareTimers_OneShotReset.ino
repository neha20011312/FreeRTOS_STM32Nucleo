#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"  

TimerHandle_t resetTimer;

void timeoutCallback(TimerHandle_t resetTimer)
{
  Serial.print("Timeout occured: ");
  Serial.println(xTaskGetTickCount());
}

void TimerReset(void *param)
{
  for(int i=0;i<3;i++)
  {
    vTaskDelay(pdMS_TO_TICKS(2000));
    if(xTimerReset(resetTimer, 0))
    {
      Serial.print("Timer reset:");
      Serial.println(xTaskGetTickCount());
    }
    else 
    {
      Serial.println("Timer reset failed");
    }
  }
  vTaskDelete(NULL);
}
void setup()
{
    Serial.begin(115200);

    BaseType_t printTim, timerResetTask;

    resetTimer  = xTimerCreate("TimeoutTimer",  pdMS_TO_TICKS(5000), pdFALSE, NULL, timeoutCallback);
    if (resetTimer == NULL) {
      Serial.println("Timer creation failed");
      while (1) {}
    }
    printTim = xTimerStart(resetTimer, 0);
    if(printTim == pdFAIL)
    {
      Serial.println("Timer start failed");
      while(1) {}
    }

    timerResetTask = xTaskCreate(TimerReset, "TimerReset", configMINIMAL_STACK_SIZE, NULL,2,NULL);
    if(timerResetTask == pdFAIL)
    {
      Serial.println("Task creation failed");
      while(1) {}
    }
    vTaskStartScheduler();
}

void loop() {
  // never reaches
}
