#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h" // declares all semaphore and mutex APIs

// Pin configuration
#define BUTTON_PIN 0   // Button connected to D0
#define LED_PIN 13     // Internal LED - PC13
#define DEBOUNCE_MS 30 // ignore edges within 50 ms of the last accepted one

SemaphoreHandle_t buttonSem; // handle to the semaphore, shared by ISR and task

// Interrupt Service Routine
void buttonISR()
{
    /* Flag the kernel will set to pdTRUE if our give wakes a task that
    outranks the one we interrupted. It must start as pdFALSE. */
    BaseType_t higherPriorityTaskWoken = pdFALSE;
    /* Gives semaphore; which moves the handler task from Blocked to Ready. */
    xSemaphoreGiveFromISR(buttonSem, &higherPriorityTaskWoken);
    /* If the flag is pdTRUE this marks PendSV pending, so the switch to the
    handler happens as soon as this ISR exits. If pdFALSE it does nothing. */
    portYIELD_FROM_ISR(higherPriorityTaskWoken);
}

void ButtonTask(void *param)
{
    while (1)
    {
        // Wakes on ANY falling edge: a real press or a bounce glitch.
        xSemaphoreTake(buttonSem, portMAX_DELAY);

        // adding debounce timer, task is blocked
        vTaskDelay(pdMS_TO_TICKS(DEBOUNCE_MS));

        // Bounce edges during the wait each gave the semaphore. Clear the extras
        // (timeout 0 = don't wait) so they don't trigger phantom events.
        while (xSemaphoreTake(buttonSem, 0) == pdTRUE)
        {
        }

        // Still LOW after settling = genuine press. HIGH = it was a release glitch.
        if (digitalRead(BUTTON_PIN) == LOW)
        {
            digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
            Serial.print("Press confirmed at tick: ");
            Serial.println(xTaskGetTickCount());
        }
    }
}

void setup()
{
    Serial.begin(115200);

    BaseType_t button;

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(LED_PIN, OUTPUT);

    digitalWrite(LED_PIN, LOW); // Initial LED state

    // Create the semaphore
    buttonSem = xSemaphoreCreateBinary();

    if (buttonSem == NULL)
    {
        Serial.println("Semaphore creation failed!");
        while (1)
        {
        }
    }

    // Create the task
    button = xTaskCreate(ButtonTask, "ButtonTask", configMINIMAL_STACK_SIZE, NULL, 3, NULL);
    if(button == pdFAIL)
    {
        Serial.println("Task not created");
        while(1) {}
    }

    // Register the button interrupt
    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN),buttonISR,FALLING);

    // Start scheduler
    vTaskStartScheduler();
}

void loop()
{
    //never reaches
}
