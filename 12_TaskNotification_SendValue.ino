#include "FreeRTOS.h"
#include "task.h"

TaskHandle_t receiverHandle; 

void senderTask(void *param)
{
  uint32_t value = 10;
  while(1) {
    if(xTaskNotify(receiverHandle,value,eSetValueWithOverwrite))
    {
      Serial.print("Sent: ");
      Serial.println(value);
      value += 10;
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void receiverTask(void *param)
{
  while(1){
  uint32_t receivedValue;
  if(xTaskNotifyWait( 0,0,&receivedValue,portMAX_DELAY))
  {
    Serial.print("Received: ");
    Serial.println(receivedValue);
  }
  }
}

void setup()
{
  Serial.begin(115200);
  BaseType_t sender,receiver;

  sender = xTaskCreate(senderTask,"Sender",configMINIMAL_STACK_SIZE,NULL,3,NULL);
  receiver = xTaskCreate(receiverTask,"Receiver",configMINIMAL_STACK_SIZE,NULL,2,&receiverHandle);

  if((sender == pdFAIL) || (receiver == pdFAIL))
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

/*Case: eSetValueWithoutOverwrite*/
/*
void senderTask(void *param)
{
  uint32_t value = 10;
  while(1) {
    if(xTaskNotify(receiverHandle,value,eSetValueWithoutOverwrite))
    {
      Serial.print("Sent: ");
      Serial.println(value);
      value += 10;
    }
    else
    {
      Serial.println("Notification not sent");
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void receiverTask(void *param)
{
  while(1){
  uint32_t receivedValue;
  if(xTaskNotifyWait( 0,0,&receivedValue,portMAX_DELAY))
  {
    Serial.print("Received: ");
    Serial.println(receivedValue);
     vTaskDelay(pdMS_TO_TICKS(2000));
  }
  }
}
*/