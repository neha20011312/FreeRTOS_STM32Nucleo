#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

uint32_t counterA = 100;
uint32_t counterB = 200;
QueueHandle_t CounterQueue; // global declaration so that even task function can use them

void ProducerTaskA(void *param)
{
  while(1)
  {
    if(xQueueSend(CounterQueue,&counterA,0) == pdPASS)
    {
      Serial.print("Producer A sent: ");
      Serial.println(counterA);
      vTaskDelay(pdMS_TO_TICKS(1000));
    }
    else 
    {
      Serial.println("Queue full");
      vTaskDelay(pdMS_TO_TICKS(500));
    }
  }
}

void ProducerTaskB(void *param)
{
  while(1)
  {
    if(xQueueSend(CounterQueue,&counterB,0) == pdPASS)
    {
      Serial.print("Producer B sent: ");
      Serial.println(counterB);
      vTaskDelay(pdMS_TO_TICKS(1500));
    }
    else 
    {
      Serial.println("Queue full");
      vTaskDelay(pdMS_TO_TICKS(500));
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
  
  BaseType_t Consumer,ProducerA, ProducerB;

  CounterQueue = xQueueCreate(5,sizeof(uint32_t));
  ProducerA = xTaskCreate(ProducerTaskA,"Producer_TaskA",configMINIMAL_STACK_SIZE,NULL,2,NULL);
  ProducerB = xTaskCreate(ProducerTaskB,"Producer_TaskB",configMINIMAL_STACK_SIZE,NULL,2,NULL);
  Consumer = xTaskCreate(ConsumerTask,"Consumer_Task",configMINIMAL_STACK_SIZE,NULL,2,NULL);

  if(CounterQueue == NULL)
  {
    Serial.println("Queue not created");
  }

  if((ProducerA == pdFAIL) || (ProducerB == pdFAIL) || (Consumer == pdFAIL))
  {
    Serial.println("Task not created");
  }

  vTaskStartScheduler();
}


void loop()
{
  //never reaches here
}
