#include "FreeRTOS.h"
#include "task.h"


// Pin configuration
#define BUTTON_PIN 0 // Button connected to D0
#define LED_PIN 13   // Internal LED - PC13

TaskHandle_t buttonTaskHandle = NULL;

void buttonISR()
{
    BaseType_t higherPriorityTaskWoken = pdFALSE;

    vTaskNotifyGiveFromISR(
        buttonTaskHandle,
        &higherPriorityTaskWoken);

    // Use the ISR-yield mechanism provided by your port.
    portYIELD_FROM_ISR(higherPriorityTaskWoken);
}

void ButtonTask(void *pvParameters)
{
    while (1)
    {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        digitalWrite(LED_PIN, !digitalRead(LED_PIN));
        Serial.println("Button pressed!");
    }
}

void setup()
{
    Serial.begin(115200);

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(LED_PIN, OUTPUT);

    buttonTaskHandle = NULL;

    xTaskCreate(ButtonTask, "ButtonTask", 256, NULL, 3, &buttonTaskHandle);

    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING);

    vTaskStartScheduler();
}

void loop() {}