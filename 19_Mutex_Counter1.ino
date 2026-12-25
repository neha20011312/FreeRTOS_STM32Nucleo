/********************************** Resource Protected **********************************/
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

SemaphoreHandle_t counterMutex;
uint16_t sharedCounter = 0;
volatile bool task1Done = false;
volatile bool task2Done = false;

void Counter1(void *param)
{
    int i = 0;
    while(i < 1000)
    {
      /* take/give mutex inside loop to protext individual increments */
      xSemaphoreTake(counterMutex, portMAX_DELAY); 
      uint16_t temp = sharedCounter;
      taskYIELD();
      temp++;
      sharedCounter = temp;
      i++;
      xSemaphoreGive(counterMutex);
    }
    task1Done = true; //set flag after incrementing 1000 times
    vTaskDelete(NULL);
}

void Counter2(void *param)
{
    int i = 0;
    while(i < 1000)
    {
      /* take/give mutex inside loop to protext individual increments */
      xSemaphoreTake(counterMutex, portMAX_DELAY); 
      uint16_t temp = sharedCounter;
      taskYIELD();
      temp++;
      sharedCounter = temp;
      i++;
      xSemaphoreGive(counterMutex);
    }
    task2Done = true; //set flag after incrementing 1000 times
    vTaskDelete(NULL);
}

void CheckTaskStatus(void *param)
{
  while(1)
  {
    if((task1Done == true) && (task2Done == true))
    {
      Serial.println(sharedCounter);
      vTaskDelete(NULL);
    }
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}
void setup()
{
    Serial.begin(115200);
    BaseType_t Count1,Count2,taskStatus;

    counterMutex = xSemaphoreCreateMutex();
    if (counterMutex == NULL)
    {
        Serial.println("Mutex creation failed");
        while (1) {}
    }

    Count1 = xTaskCreate(Counter1, "Counter1", configMINIMAL_STACK_SIZE, NULL, 3, NULL);
    Count2 = xTaskCreate(Counter2, "Counter2", configMINIMAL_STACK_SIZE, NULL, 3, NULL);
    taskStatus = xTaskCreate(CheckTaskStatus, "CheckTaskStatus", configMINIMAL_STACK_SIZE, NULL, 3, NULL);
    if((Count1 == pdFAIL) || (Count2 == pdFAIL) || (taskStatus == pdFAIL))
    {
        Serial.println("Task creation failed");
        while (1) {}
    }
    vTaskStartScheduler();
}

void loop()
{
    // never reaches
}

/*************************** No Resouce Protection *************************/
// #include "FreeRTOS.h"
// #include "task.h"
// #include "semphr.h"

// // SemaphoreHandle_t counterMutex;
// uint16_t sharedCounter = 0;
// volatile bool task1Done = false;
// volatile bool task2Done = false;

// void Counter1(void *param)
// {
//     {
//         // if (xSemaphoreTake(counterMutex, portMAX_DELAY))
//         {
//           int i=0;
//           {
//             // sharedCounter++;
//             uint16_t temp = sharedCounter;
//             taskYIELD();
//             temp++;
//             sharedCounter = temp;
//             i++;
//           }
//           task1Done = true;
//           vTaskDelete(NULL);
//           // xSemaphoreGive(counterMutex);
//         }
//     }
// }

// void Counter2(void *param)
// {
//     {
//         // if (xSemaphoreTake(counterMutex, portMAX_DELAY))
//         {
//           int i=0;
//           while(i<1000)
//           {
//             // sharedCounter++;
//             uint16_t temp = sharedCounter;
//             taskYIELD();
//             temp++;
//             sharedCounter = temp;
//             i++;
//           }
//           task2Done = true;
//           vTaskDelete(NULL);
//             // xSemaphoreGive(counterMutex);
//         }
//     }
// }

// void CheckTaskStatus(void *param)
// {
//   while(1)
//   {
//     if((task1Done == true) && (task2Done == true))
//     {
//       Serial.println(sharedCounter);
//       vTaskDelete(NULL);
//     }
//     vTaskDelay(pdMS_TO_TICKS(10));
//   }
// }
// void setup()
// {
//     Serial.begin(115200);
//     BaseType_t Count1,Count2,taskStatus;

//     // counterMutex = xSemaphoreCreateMutex();
//     // if (counterMutex == NULL)
//     // {
//     //     Serial.println("Mutex creation failed");
//     //     while (1) {}
//     // }

//     Count1 = xTaskCreate(Counter1, "Counter1", configMINIMAL_STACK_SIZE, NULL, 3, NULL);
//     Count2 = xTaskCreate(Counter2, "Counter2", configMINIMAL_STACK_SIZE, NULL, 3, NULL);
//     taskStatus = xTaskCreate(CheckTaskStatus, "CheckTaskStatus", configMINIMAL_STACK_SIZE, NULL, 3, NULL);
//     if((Count1 == pdFAIL) || (Count2 == pdFAIL) || (taskStatus == pdFAIL))
//     {
//         Serial.println("Task creation failed");
//         while (1) {}
//     }
//     vTaskStartScheduler();
// }

// void loop()
// {
//     // never reaches
// }
