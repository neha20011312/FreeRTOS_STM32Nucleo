/**********************************************************************************
 * Test with both USE_MUTEX 0 and 1
 * 0 should give garbled value
 * 1 shou;d give correct printing
 **********************************************************************************/
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h" 

#define USE_MUTEX 0 // 0 = unprotected (expect garbling), 1 = mutex-protected

SemaphoreHandle_t xPrintMutex;

void vPrintTask(void *pvParameters)
{
    // Both tasks run this same function. Each gets its own message through
    // xTaskCreate's pvParameters (4th parameter, from Lesson 3).
    const char *msg = (const char *)pvParameters;

    for (;;)
    {
#if USE_MUTEX
        // Blocks until the mutex is free, then this task becomes its owner.
        // portMAX_DELAY = wait forever (fine for this demo; Q3 covers why you'd avoid it).
        xSemaphoreTake(xPrintMutex, portMAX_DELAY);
#endif
        Serial.println(msg); // the shared resource
#if USE_MUTEX
                             // Releases it. Only the owner may do this. If a higher-priority task was
        // waiting, it becomes Ready and preempts us right here.
        xSemaphoreGive(xPrintMutex);

        // Without this delay, a task can give and immediately retake the mutex
        // within its own time slice, and the other task rarely gets a turn.
        vTaskDelay(pdMS_TO_TICKS(10));
#endif
    }
}

void setup()
{
    Serial.begin(115200);

    // Creates a mutex that starts AVAILABLE (a binary semaphore starts empty).
    // Returns NULL if the heap can't hold it.
    xPrintMutex = xSemaphoreCreateMutex();
    if (xPrintMutex == NULL)
    {
        while (1)
        {
        }
    }

    // Same priority (1) for both, like your Lesson 4 round-robin test.
    xTaskCreate(vPrintTask, "PrintA", configMINIMAL_STACK_SIZE * 2,
                (void *)"AAAAAAAAAA task A is printing a long line", 1, NULL);
    xTaskCreate(vPrintTask, "PrintB", configMINIMAL_STACK_SIZE * 2,
                (void *)"BBBBBBBBBB task B is printing a long line", 1, NULL);

    vTaskStartScheduler();
}

void loop()
{
    delay(10);
}
