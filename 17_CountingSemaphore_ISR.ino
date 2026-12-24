#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

// Pin configuration
#define BUTTON_PIN 0   // Button connected to D0
#define LED_PIN 13     // Internal LED - PC13
#define DEBOUNCE_MS 30 

SemaphoreHandle_t buttonSem;

// ISR
void buttonISR()
{
    BaseType_t higherPriorityTaskWoken = pdFALSE;
    xSemaphoreGiveFromISR(buttonSem, &higherPriorityTaskWoken);
    portYIELD_FROM_ISR(higherPriorityTaskWoken);
}

void ButtonTask(void *pvParameters)
{
    while (1)
    {
        // Wakes on ANY falling edge, both a real press or a bounce glitch.
        xSemaphoreTake(buttonSem, portMAX_DELAY);

        Serial.print("Handling event, still pending: ");
        Serial.println(uxSemaphoreGetCount(buttonSem)); 

        vTaskDelay(pdMS_TO_TICKS(1000)); 
    }
}

void setup()
{
    Serial.begin(115200);
    BaseType_t Button;

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(LED_PIN, OUTPUT);

    digitalWrite(LED_PIN, LOW); // Initial LED state

    buttonSem = xSemaphoreCreateCounting(10, 0);

    if (buttonSem == NULL)
    {
        Serial.println("Semaphore creation failed!");
        while (1) {}
    }

    // Create the task
    Button = xTaskCreate(ButtonTask, "ButtonTask", 256, NULL, 3, NULL);
    if(Button == pdFAIL)
    {
        Serial.println("Task not created");
        while(1) {}
    }

    // Register the button interrupt
    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING);

    // Start scheduler
    vTaskStartScheduler();
}

void loop()
{
}
