#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

uint16_t value;
SemaphoreHandle_t DataReadySem;

void Sensor(void *param)
{
  while(1)
  {
    value+=1;
    Serial.println("sensor data ready");
    if(xSemaphoreGive(DataReadySem) != pdTRUE)
    {
      Serial.println("Semaphore give failed");
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void Process(void *param)
{
  while(1)
  {
    if(xSemaphoreTake(DataReadySem,portMAX_DELAY) == pdTRUE)
    {
      Serial.print("processed data: ");
      Serial.println(value);
    }
  }
}

void setup()
{
  Serial.begin(115200);
  BaseType_t sensorTask,processingTask;
  
  DataReadySem = xSemaphoreCreateBinary();
  if(DataReadySem == NULL)
  {
    Serial.println("Semaphore creation failed");
    while(1){}
  }

  sensorTask = xTaskCreate(Sensor,"sensorTask",configMINIMAL_STACK_SIZE,NULL,2,NULL);
  processingTask = xTaskCreate(Process,"processingTask",configMINIMAL_STACK_SIZE,NULL,3,NULL);

  if((sensorTask == pdFAIL) || (processingTask == pdFAIL))
  {
    Serial.println("Task not created");
    while(1) {}
  }
  vTaskStartScheduler();
}

void loop() 
{
  //never reaches
}