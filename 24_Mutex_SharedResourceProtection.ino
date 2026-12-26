/**********************************************************************************
 * Test with both USE_MUTEX 0 and 1
 * 0 should give garbled value
 * 1 should give correct printing
 **********************************************************************************/
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h" 

#define USE_MUTEX 0

SemaphoreHandle_t PrintMutex;

void PrintTask(void *param)
{
    const char *msg = (const char *)param;
    while(1)
    {
      #if USE_MUTEX
        xSemaphoreTake(PrintMutex, portMAX_DELAY);
      #endif
      Serial.println(msg); // the shared resource
      #if USE_MUTEX
        xSemaphoreGive(PrintMutex);
        // Without this delay, a task can give and immediately retake the mutex
        // within its own time slice, and the other task rarely gets a turn.
        vTaskDelay(pdMS_TO_TICKS(10));
      #endif
    }
}

void setup()
{
    Serial.begin(115200);
    BaseType_t StatusA, StatusB;

    PrintMutex = xSemaphoreCreateMutex();
    if (PrintMutex == NULL)
    {
      Serial.println("Mutex not created");
      while (1) {}
    }

    // Same priority 1 for both
    StatusA = xTaskCreate(PrintTask, "PrintA", configMINIMAL_STACK_SIZE,
                (void *)"AAAAAAAAAA task A is printing a long line", 1, NULL);
    StatusB = xTaskCreate(PrintTask, "PrintB", configMINIMAL_STACK_SIZE,
                (void *)"BBBBBBBBBB task B is printing a long line", 1, NULL);

  if((StatusA == pdFAIL) || (StatusB == pdFAIL))
  {
    Serial.println("Tasks not created");
    while (1) {}
  }
    vTaskStartScheduler();
}

void loop()
{
  //never reaches
}
