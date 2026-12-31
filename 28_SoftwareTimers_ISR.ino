#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"  

#define BUTTON_PIN 0

TimerHandle_t FlashTimer;    
TimerHandle_t LedOffTimer;   
TimerHandle_t UptimeTimer;   

static volatile TickType_t pressTick = 0;   // written in the ISR, read in a callback

/*timer callback functions*/

void FlashCallback(TimerHandle_t xTimer)
{
    digitalWrite(LED_BUILTIN, HIGH); // LED on - it's active-high on this board

    // Timers can start other timers. The 2nd parameter is the caller's block time
    // if the command queue is full. Inside a callback it MUST be 0.
    xTimerStart(LedOffTimer, 0);

    Serial.print("Flash timer fired, ticks since press = ");
    Serial.println(xTaskGetTickCount() - pressTick);
}

void LedOffCallback(TimerHandle_t xTimer)
{
    digitalWrite(LED_BUILTIN, LOW);
    Serial.println("LED off");
}

void UptimeCallback(TimerHandle_t xTimer)
{
    Serial.print("Uptime (s): ");
    Serial.println(xTaskGetTickCount() / configTICK_RATE_HZ);

    // adding delay in callback function
    // vTaskDelay(pdMS_TO_TICKS(4000));
}

/*ISR handler*/
void buttonISR()
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    pressTick = xTaskGetTickCountFromISR();

    xTimerStartFromISR(FlashTimer, &xHigherPriorityTaskWoken);

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void setup() {
    Serial.begin(115200);
    BaseType_t upTimer;
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(LED_BUILTIN, OUTPUT);

    FlashTimer  = xTimerCreate("Flash",  pdMS_TO_TICKS(3000), pdFALSE, NULL, FlashCallback); // one-shot: fires 3s after a button press
    LedOffTimer = xTimerCreate("LedOff", pdMS_TO_TICKS(1000),  pdFALSE, NULL, LedOffCallback); // one-shot: ends the flash after 200ms
    UptimeTimer = xTimerCreate("Uptime", pdMS_TO_TICKS(5000), pdTRUE,  NULL, UptimeCallback); // auto-reload: prints uptime every 5s

    if ((FlashTimer == NULL) || (LedOffTimer == NULL) || (UptimeTimer == NULL))
    {
        Serial.println("Timer creation failed!");
        while (1) {}
    }

    upTimer = xTimerStart(UptimeTimer, 0);
    if(upTimer == pdFAIL)
    {
      Serial.println("Timer start failed");
      while(1) {}
    }
    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING);

    vTaskStartScheduler();
}

void loop() { /*never reaches*/ }

