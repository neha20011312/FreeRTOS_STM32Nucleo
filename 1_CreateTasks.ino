#include "FreeRTOS.h"
#include "task.h"

//taks functions 
void TaskA(void * param)
{
  while(1) 
  {
    Serial.println("Task A running");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void TaskB(void * param)
{
  while(1) 
  {
    Serial.println("Task B running");
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

//Setup function
void setup() 
{
  Serial.begin(115200);
  
  xTaskCreate(TaskA,"1000A",configMINIMAL_STACK_SIZE,NULL,2,NULL);
  xTaskCreate(TaskB,"500B",configMINIMAL_STACK_SIZE,NULL,2,NULL);

  vTaskStartScheduler();
}

void loop()
{
  // never reahces
}