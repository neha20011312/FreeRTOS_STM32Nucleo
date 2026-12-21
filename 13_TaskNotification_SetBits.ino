#include "FreeRTOS.h"
#include "task.h"

#define EVENT_A (1 << 0)
#define EVENT_B (1 << 1)

TaskHandle_t receiverHandle; 

void EventTask(void *param)
{
  uint32_t value=EVENT_A;
  while(1)
  {
    if(xTaskNotify(receiverHandle,value,eSetBits))
    {
      Serial.print("Sent: ");
      Serial.println(value);
    }
    else
    {
      Serial.println("Notification not sent");
    }

    // Alternate between EVENT_A and EVENT_B
    if(value == EVENT_A)
    {
      value = EVENT_B;
    }
    else
    {
      value = EVENT_A;
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void HandlerTask(void *param)
{
  while(1){
  uint32_t receivedValue;
  if(xTaskNotifyWait( 0,EVENT_A | EVENT_B ,&receivedValue,portMAX_DELAY))  //2nd param tells which bits to be cleared
  {
    Serial.print("Received: ");
    if(receivedValue & EVENT_A)
    Serial.println("EVENT A");
    if(receivedValue & EVENT_B) 
    Serial.println("EVENT B");
  }
  }
}

void setup()
{
  Serial.begin(115200);
  BaseType_t eventTask,handlerTask;

  eventTask = xTaskCreate(EventTask,"eventTask",configMINIMAL_STACK_SIZE,NULL,3,NULL);
  handlerTask = xTaskCreate(HandlerTask,"handlerTask",configMINIMAL_STACK_SIZE,NULL,2,&receiverHandle);

  if((eventTask == pdFAIL) || (handlerTask == pdFAIL))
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