#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

/* The struct to be sent through the queue
one reading with a state and a timestamp. */
typedef struct
{
    uint8_t state;      // button state: 1 = pressed, 0 = released
    uint32_t timestamp; // tick count at the moment of reading
} ButtonEvent_t;

QueueHandle_t xButtonQueue;
/* Global handle to the queue itself — both tasks need to reference the same
queue instance, so it must be visible to both  */

#define BUTTON_PIN 0 // D0 on the Nucleo

void vProducerTask(void *pvParameters)
{
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    /* INPUT_PULLUP: pin reads HIGH when button is NOT pressed (pulled up
     internally), and LOW when pressed (button connects it to GND). */

    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xPeriod = pdMS_TO_TICKS(10);

    while
    {
        ButtonEvent_t event;
        event.state = (digitalRead(BUTTON_PIN) == LOW) ? 1 : 0; // pressed = 1
        event.timestamp = xTaskGetTickCount();
        TickType_t beforeSend = xTaskGetTickCount();

        // xQueueSend: copies the ENTIRE ButtonEvent_t struct by value
        xQueueSend(xButtonQueue, &event, portMAX_DELAY);

        TickType_t waited = xTaskGetTickCount() - beforeSend;
        if (waited > 0)
        {
            Serial.print("Producer blocked for ticks: ");
            Serial.println(waited);
        }
        vTaskDelayUntil(&xLastWakeTime, xPeriod);
    }
}

void vConsumerTask(void *pvParameters)
{
    ButtonEvent_t receivedEvent;

    for (;;)
    {
        /* xQueueReceive: blocks (portMAX_DELAY = forever) until the
        producer sends something, then COPIES that item's bytes into
        receivedEvent. */
        if (xQueueReceive(xButtonQueue, &receivedEvent, portMAX_DELAY) == pdPASS)
        {
            Serial.print("Button state: ");
            Serial.print(receivedEvent.state);
            Serial.print(" at tick: ");
            Serial.println(receivedEvent.timestamp);
            vTaskDelay(pdMS_TO_TICKS(50)); // artificially slow the consumer down
        }
    }
}

void setup()
{
    Serial.begin(115200);
    Serial.println("Queue demo starting...");

    // Queue of 5 slots, each holding one ButtonEvent_t struct.
    xButtonQueue = xQueueCreate(5, sizeof(ButtonEvent_t));

    if (xButtonQueue == NULL)
    {
        Serial.println("Queue creation failed!");
        while (1)
        {
        }
    }

    xTaskCreate(vProducerTask, "Producer", configMINIMAL_STACK_SIZE, NULL, 2, NULL);
    xTaskCreate(vConsumerTask, "Consumer", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

    vTaskStartScheduler();
}

void loop()
{
    delay(10);
}
