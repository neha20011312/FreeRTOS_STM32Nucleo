#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"   //declares the software timer API

TimerHandle_t printTimer;

void printCallback(TimerHandle_t printTimer)
{
  Serial.print("Timer callback executed: ");
  Serial.println(xTaskGetTickCount());
}

void setup() {
    Serial.begin(115200);

    BaseType_t printTim;
    // Params: name (debug only), period in ticks, auto-reload? (pdFALSE = one-shot,
    // pdTRUE = repeating), timer ID (unused here), callback.
    printTimer  = xTimerCreate("Print",  pdMS_TO_TICKS(1000), pdTRUE, NULL, printCallback);

    if (printTimer == NULL) {
      Serial.println("Timer creation failed");
      while (1) {}
    }

    // Before the scheduler starts, this command waits in the daemon's queue.
    // The time period is counted from when the scheduler starts.
    printTim = xTimerStart(printTimer, 0);
    if(printTim == pdFAIL)
    {
      Serial.println("Timer start failed");
      while(1) {}
    }
    vTaskStartScheduler();
}

void loop() {
  // never reaches
}
