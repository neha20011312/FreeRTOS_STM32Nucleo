#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

SemaphoreHandle_t PriorityMutex;
volatile uint32_t workCounter=0;

void Low (void *param)
{
    Serial.print("Low priority: "); //initial priority
    Serial.println(uxTaskPriorityGet(NULL));
    xSemaphoreTake(PriorityMutex,portMAX_DELAY);
    Serial.println("Low acquired mutex");
    Serial.print("Low priority: "); //priority after aquaring mutex
    Serial.println(uxTaskPriorityGet(NULL));
    //performing some cpu heavy work while holding mutex
    for(uint32_t i = 0; i < 5000000; i++)
    {
        workCounter++;
        if(i % 500000 == 0)
        {
            Serial.print("Low priority: "); // priority while performing cpu heavy work
            Serial.println(uxTaskPriorityGet(NULL));
            //here priority inversion will occur, priority will change from 1 to 3 to match high
        }
    }
    Serial.println("Low released mutex");
    xSemaphoreGive(PriorityMutex);
    Serial.print("Low priority: "); //priority after releasing mutex
    Serial.println(uxTaskPriorityGet(NULL));
    vTaskDelete(NULL);
}

void Medium (void *param)
{
  vTaskDelay(pdMS_TO_TICKS(150));
  //performing some cpu heavy work
  for(int i=0;i<100000;i++)
    {}
  vTaskDelete(NULL);
}

void High (void *param)
{
  vTaskDelay(pdMS_TO_TICKS(100));
  if(xSemaphoreTake(PriorityMutex,portMAX_DELAY))
  {
    Serial.println("High acquired mutex");
    xSemaphoreGive(PriorityMutex);
    vTaskDelete(NULL);
  }
}

void setup()
{
  Serial.begin(115200);
  BaseType_t LowT,MediumT,HighT;

  PriorityMutex = xSemaphoreCreateMutex();
  if(PriorityMutex == NULL)
  {
    Serial.println("Mutex creation failed");
    while(1) {}
  }

  LowT = xTaskCreate(Low,"Low",configMINIMAL_STACK_SIZE,NULL,1,NULL);
  MediumT = xTaskCreate(Medium,"Medium",configMINIMAL_STACK_SIZE,NULL,2,NULL);
  HighT = xTaskCreate(High,"High",configMINIMAL_STACK_SIZE,NULL,3,NULL);
  if((LowT == pdFAIL) || (MediumT == pdFAIL) || (HighT == pdFAIL))
  {
    Serial.println("Task creation failed");
    while(1) {}
  }

  vTaskStartScheduler();
}

void loop()
{
  // never reaches
}
