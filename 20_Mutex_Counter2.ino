#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

SemaphoreHandle_t counterMutex;
uint16_t sharedCounter = 0;

void Counter1(void *param)
{
    while (1)
    {
        if (xSemaphoreTake(counterMutex, portMAX_DELAY))
        {
            sharedCounter++;
            Serial.print("Counter 1:");
            Serial.println(sharedCounter);
            xSemaphoreGive(counterMutex);
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
}

void Counter2(void *param)
{
    while (1)
    {
        if (xSemaphoreTake(counterMutex, portMAX_DELAY))
        {
            sharedCounter++;
            Serial.print("Counter 2:");
            Serial.println(sharedCounter);
            xSemaphoreGive(counterMutex);
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
}

void setup()
{
    Serial.begin(115200);
    BaseType_t Count1,Count2;

    counterMutex = xSemaphoreCreateMutex();
    if (counterMutex == NULL)
    {
        Serial.println("Mutex creation failed");
        while (1) {}
    }

    Count1 = xTaskCreate(Counter1, "Counter1", configMINIMAL_STACK_SIZE, NULL, 3, NULL);
    Count2 = xTaskCreate(Counter2, "Counter2", configMINIMAL_STACK_SIZE, NULL, 3, NULL);

    if((Count1 == pdFAIL) || (Count2 == pdFAIL))
    {
        Serial.println("Task creation failed");
        while (1) {}
    }
    vTaskStartScheduler();
}

void loop()
{
    // never reaches
}