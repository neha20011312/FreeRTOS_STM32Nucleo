#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

/* The struct to be sent through the queue one reading with a state and a timestamp. */
typedef struct
{
    uint8_t state;      // button state: 1 = pressed, 0 = released
    uint32_t timestamp; // tick count at the moment of reading
} ButtonEvent_t;

QueueHandle_t xButtonQueue;

#define BUTTON_PIN 0 // D0 on the Nucleo

void vProducerTask(void *param)
{
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    /* INPUT_PULLUP: pin reads HIGH when button is NOT pressed (pulled up
     internally), and LOW when pressed (button connects it to GND). */

    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xPeriod = pdMS_TO_TICKS(200);

    while(1)
    {
        ButtonEvent_t event;
        event.state = (digitalRead(BUTTON_PIN) == LOW) ? 1 : 0; // button_pin == 0 then state = 1
        event.timestamp = xTaskGetTickCount();

        // xQueueSend: copies the ENTIRE ButtonEvent_t struct by value
        xQueueSend(xButtonQueue, &event, portMAX_DELAY);

        vTaskDelayUntil(&xLastWakeTime, xPeriod);
    }
}

void ConsumerTask(void *param)
{
    ButtonEvent_t receivedEvent;

    while(1)
    {
        if (xQueueReceive(xButtonQueue, &receivedEvent, portMAX_DELAY) == pdPASS)
        {
            Serial.print("Button state: ");
            Serial.print(receivedEvent.state);
            Serial.print(" at tick: ");
            Serial.println(receivedEvent.timestamp);
        }
    }
}

void setup()
{
    Serial.begin(115200);

    BaseType_t Producer,Comsumer;
    // Queue of 5 slots, each holding one ButtonEvent_t struct.
    xButtonQueue = xQueueCreate(5, sizeof(ButtonEvent_t));

    if (xButtonQueue == NULL)
    {
        Serial.println("Queue creation failed!");
        while (1)
        {
        }
    }

    Producer = xTaskCreate(ProducerTask, "Producer", configMINIMAL_STACK_SIZE, NULL, 2, NULL);
    Comsumer = xTaskCreate(ConsumerTask, "Consumer", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

    if((Profucer == pdFAIL) || (Comsumer == pdFAIL))
    {
        Serial.println("Task crreation failed");
        while(1){}
    }
    vTaskStartScheduler(); 
}

void loop()
{
    //never reaches here 
}

