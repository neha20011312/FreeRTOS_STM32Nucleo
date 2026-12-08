#include "FreeRTOS.h"
#include "task.h"

void HeartBeat(void *param)
{
  while(1) {
  Serial.println("Heartbeat");
  vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void Status(void *param)
{
  while(1) {
    uint32_t uptimeSec = xTaskGetTickCount() / configTICK_RATE_HZ;
    Serial.print("System Uptime: ");
Serial.print(uptimeSec);
Serial.println(" seconds");
  vTaskDelay(pdMS_TO_TICKS(5000));
  }
}

void setup() 
{
  Serial.begin(115200);

  BaseType_t Heart_Beat, Sts;
  Heart_Beat = xTaskCreate(HeartBeat,"HeartBeat",configMINIMAL_STACK_SIZE,NULL,2,NULL);
  Sts = xTaskCreate(Status,"Status",configMINIMAL_STACK_SIZE,NULL,2,NULL);

  if((Heart_Beat != pdPASS) || (Sts != pdPASS))
  {
    Serial.println("Task Creation unsuccessful");
    while(1) {}
  }

  vTaskStartScheduler();
}

void loop() 
{
  //should never reach
}