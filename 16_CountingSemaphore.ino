#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

SemaphoreHandle_t count;

void sensorTask(void *param)
{
  while(1)
  {
    if(xSemaphoreGive(count))
    {
      Serial.print("Sensor Event Generated:");
      Serial.println(uxSemaphoreGetCount(count));
    }
    else
    Serial.println("Event Lost: Semaphore Full");

    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void processTask (void *param)
{
  while(1)
  {
    if(xSemaphoreTake(count, portMAX_DELAY))
    { 
      Serial.println("Semaphore successfully taken");
      vTaskDelay(pdMS_TO_TICKS(2000));
    }

  }
}

void setup() {
  Serial.begin(115200);
  BaseType_t sensor, process;

  count = xSemaphoreCreateCounting(5,0);
    if(count == NULL)
  {
    Serial.println("Semaphore not created");
    while(1) {}
  }

  sensor = xTaskCreate(sensorTask,"SensorTask",configMINIMAL_STACK_SIZE,NULL,2,NULL);
  process = xTaskCreate(processTask,"processTask",configMINIMAL_STACK_SIZE,NULL,3,NULL);
  if((sensor == pdFAIL) || (process == pdFAIL))
  {
    Serial.println("Task not created");
    while(1) {}
  }

  vTaskStartScheduler();
}

void loop() {
  // never reaches
}
