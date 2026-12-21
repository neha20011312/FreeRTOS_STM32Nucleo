#include "FreeRTOS.h"
#include "task.h"

TaskHandle_t ReceiverTaskHandle = NULL;

void SenderTask(void *param)
{
  while(1) 
  {
    xTaskNotifyGive(ReceiverTaskHandle);
    Serial.println("Notification sent");
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void ReceiverTask(void *param) 
{
  while(1)
  {
    uint32_t notifCount;
    notifCount = ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    Serial.print("Notification count: ");
    Serial.println(notifCount);
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

void setup() {
  Serial.begin(115200);
  
  BaseType_t sender,receiver;

  sender = xTaskCreate(SenderTask, "Sender",configMINIMAL_STACK_SIZE,NULL,3,NULL);
  receiver = xTaskCreate(ReceiverTask, "Receiver",configMINIMAL_STACK_SIZE,NULL,2,&ReceiverTaskHandle);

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
