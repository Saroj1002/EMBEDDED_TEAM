#include <Arduino.h>
#include <FreeRTOS.h>
#include <queue.h>
QueueHandle_t tempQueue;
void TaskSensor(void *pvParameters)
{
    int temperature = 20;
    while (1)
    {
        temperature++;
        xQueueSend(
            tempQueue,      // Queue handle
            &temperature,   // Data to send
            portMAX_DELAY   // Wait forever if queue is full
        );
        Serial.print("Sent: ");
        Serial.println(temperature);
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}
void TaskDisplay(void *pvParameters)
{
    int receivedTemp;
    while (1)
    {
        xQueueReceive(
            tempQueue,      // Queue handle
            &receivedTemp,  // Buffer to store received data
            portMAX_DELAY   // Wait forever if queue empty
        );
        Serial.print("Received: ");
        Serial.println(receivedTemp);
    }
}
void setup()
{
    Serial.begin(115200);
    // Queue can store 5 integers
    tempQueue = xQueueCreate(5, sizeof(int));
    xTaskCreate(
        TaskSensor,
        "Sensor",
        2048,
        NULL,
        1,
        NULL
    );
    xTaskCreate(
        TaskDisplay,
        "Display",
        1,
        NULL,
        2048,
        NULL
    );
}
void loop()
{
} 