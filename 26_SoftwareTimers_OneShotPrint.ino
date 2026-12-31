#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"  

TimerHandle_t printTimer;

void printCallback(TimerHandle_t printTimer)
{
  Serial.print("One-Shot Timer Expired: ");
  Serial.println(xTaskGetTickCount());
}

void TimerRestart(void *param)
{
  vTaskDelay(pdMS_TO_TICKS(5000));
  while(1)
  {
    if(xTimerStart(printTimer, 0))
    {
      Serial.println("Timer restarted");
    }
    else 
    {
      Serial.println("Timer start failed");
    }
    vTaskDelay(pdMS_TO_TICKS(5000));
  }
}
void setup()
{
    Serial.begin(115200);

    BaseType_t printTim, timerRestartTask;

    printTimer  = xTimerCreate("OneShot",  pdMS_TO_TICKS(3000), pdFALSE, NULL, printCallback);
    if (printTimer == NULL) {
      Serial.println("Timer creation failed");
      while (1) {}
    }
    printTim = xTimerStart(printTimer, 0);
    if(printTim == pdFAIL)
    {
      Serial.println("Timer start failed");
      while(1) {}
    }

    timerRestartTask = xTaskCreate(TimerRestart, "TimerRestart", configMINIMAL_STACK_SIZE, NULL,2,NULL);
    if(timerRestartTask == pdFAIL)
    {
      Serial.println("Task creation failed");
      while(1) {}
    }
    vTaskStartScheduler();
}

void loop() {
  // never reaches
}
