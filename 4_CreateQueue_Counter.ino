#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

uint32_t counter = 0;
QueueHandle_t CounterQueue; // global declaration so that even task function can use them

void ProducerTask(void *param)
{
  while(1)
  {
    counter++;
    if(xQueueSend(CounterQueue,&counter,0) == pdPASS)
    {
      vTaskDelay(pdMS_TO_TICKS(1000));
    }
  }
}

void ConsumerTask(void *param)
{
  uint32_t rcounter;
  while(1)
  {
    if(xQueueReceive(CounterQueue,&rcounter,portMAX_DELAY) == pdPASS)
    {
      Serial.println(rcounter);
    }
  }
}

void setup() {
  Serial.begin(115200);
  
  BaseType_t Consumer,Producer;

  CounterQueue = xQueueCreate(5,sizeof(uint32_t));
  Producer = xTaskCreate(ProducerTask,"Producer_Task",configMINIMAL_STACK_SIZE,NULL,2,NULL);
  Consumer = xTaskCreate(ConsumerTask,"Consumer_Task",configMINIMAL_STACK_SIZE,NULL,2,NULL);

  if(CounterQueue == NULL)
  {
    Serial.println("Queue not created");
  }

  if((Producer == pdFAIL) || (Consumer == pdFAIL))
  {
    Serial.println("Task not created");
  }

  vTaskStartScheduler();
}


void loop()
{
  //never reaches here
}
