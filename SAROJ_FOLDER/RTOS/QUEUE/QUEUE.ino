#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>

QueueHandle_t tempQueue;

void TaskSensor(void *pvParameters)
{
    int temperature = 20;

    while (1)
    {
        temperature++;

        xQueueSend(
            tempQueue,
            &temperature,
            portMAX_DELAY
        );

        Serial.print("Sent: ");
        Serial.println(temperature);

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void TaskDisplay(void *pvParameters)
{
    int receivedTemp;

    while (1)
    {
        xQueueReceive(
            tempQueue,
            &receivedTemp,
            portMAX_DELAY
        );

        Serial.print("Received: ");
        Serial.println(receivedTemp);
    }
}

void setup()
{
    Serial.begin(115200);

    // Create queue: 5 elements, each of type int
    tempQueue = xQueueCreate(5, sizeof(int));

    if (tempQueue == NULL)
    {
        Serial.println("Queue creation failed!");
        while (1);
    }

    xTaskCreate(
        TaskSensor,     // Task function
        "Sensor",       // Task name
        2048,           // Stack size
        NULL,           // Parameter
        1,              // Priority
        NULL            // Task handle
    );

    xTaskCreate(
        TaskDisplay,
        "Display",
        2048,
        NULL,
        1,
        NULL
    );
}

void loop()
{
    // Nothing here
} 