#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

SemaphoreHandle_t printMutex;

void Task_A(void *param)
{
    while (1)
    {
        if (xSemaphoreTake(printMutex, portMAX_DELAY))
        {
            Serial.println("Task A: Starting");
            Serial.println("Task A: Processing");
            Serial.println("Task A: Finished");
            xSemaphoreGive(printMutex);
            vTaskDelay(pdMS_TO_TICKS(500));
        }
    }
}

void Task_B(void *param)
{
    while (1)
    {
        if (xSemaphoreTake(printMutex, portMAX_DELAY))
        {
            Serial.println("Task B: Starting");
            Serial.println("Task B: Processing");
            Serial.println("Task B: Finished");
            xSemaphoreGive(printMutex);
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
}

void setup()
{
    Serial.begin(115200);
    BaseType_t TaskA,TaskB;

    printMutex = xSemaphoreCreateMutex();
    if (printMutex == NULL)
    {
        Serial.println("Mutex creation failed");
        while (1) {}
    }

    TaskA = xTaskCreate(Task_A, "Task_A", configMINIMAL_STACK_SIZE, NULL, 2, NULL);
    TaskB = xTaskCreate(Task_B, "Task_B", configMINIMAL_STACK_SIZE, NULL, 3, NULL);

    if((TaskA == pdFAIL) || (TaskB == pdFAIL))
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