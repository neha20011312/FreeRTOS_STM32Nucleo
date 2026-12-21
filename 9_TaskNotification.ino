#include "FreeRTOS.h"
#include "task.h"

TaskHandle_t ReceiverTaskHandle = NULL;

void SenderTask(void *param)
{
  while(1) 
  {
    xTaskNotifyGive(ReceiverTaskHandle);
    Serial.println("Notification sent");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void ReceiverTask(void *param) 
{
  while(1)
  {
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    Serial.println("Notification Received");
  }
}

void setup() {
  Serial.begin(115200);
  
  BaseType_t sender,receiver;

  sender = xTaskCreate(SenderTask, "Sendor",configMINIMAL_STACK_SIZE,NULL,2,NULL);
  receiver = xTaskCreate(ReceiverTask, "Receiver",configMINIMAL_STACK_SIZE,NULL,3,&ReceiverTaskHandle);

  if((sender == pdFAIL) || (receiver == pdFAIL))
  {
    Serial.println("Task not created");
    while(1) {}
  }

  vTaskStartScheduler();
}

void loop() {
  //never reaches
}

/*Test for processing notifications one after the other before entering delay*/
/*
void ReceiverTask(void *param) 
{
  while(1)
  {
    uint32_t notifCount;
    notifCount = ulTaskNotifyTake(pdFALSE, 0);
    if(notifCount > 0)
    {
    Serial.print("Processed -> Notification count: ");
    Serial.println(notifCount);
    }
    else
    {
    vTaskDelay(pdMS_TO_TICKS(2000));
    }
  }
}
*/

/*Test for blocking indefinitely instead of polling every 2 seconds when no notification is present*/
/*
void ReceiverTask(void *param) 
{
  while(1)
  {
    uint32_t notifCount;
    notifCount = ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
    if(notifCount > 0)
    {
    Serial.print("Processed -> Notification count: ");
    Serial.println(notifCount);
    }
  }
}
*/