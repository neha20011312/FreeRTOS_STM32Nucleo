#include "FreeRTOS.h"
#include "task.h"

/************ Task functions ************/
void BlinkLED(void *pvParameters)
{
    while (1)
    {
        digitalWrite(13, HIGH);
        Serial.println("LED task is entering blocked state");
        vTaskDelay(pdMS_TO_TICKS(1000));
        digitalWrite(13, LOW);
        Serial.println("LED task is entering blocked state");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void PrintCnt(void *pvParameters)
{
    while (1)
    {
        static uint8_t count = 0;
        Serial.println(count);
        count++;
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

/************ Setup function ************/
void setup()
{
    //begin serial communication
    Serial.begin(115200);

    // Pin modes
    pinMode(13, OUTPUT); // Internal LED is connected to PA5, which is D13 on board

    // Create a task
    BaseType_t blink, printCnt;
    blink = xTaskCreate(BlinkLED,"BlinkLED",configMINIMAL_STACK_SIZE,NULL,2,NULL);
    printCnt = xTaskCreate(PrintCnt,"printCnt",configMINIMAL_STACK_SIZE,NULL,3,NULL);
    if((blink != pdPASS) || (printCnt != pdPASS))
    {
        Serial.println("Task not Created");
        while(1) {}
    }
    
    // Start the scheduler
    vTaskStartScheduler();
}

/************ Main Loop ************/
void loop()
{
    // the flow never reaches this
}
