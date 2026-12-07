#include <Arduino_FreeRTOS.h>

void Task1(void *pvParameters)
{
  while (1)
  {
    Serial.println("Task Running");
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

void setup()
{
  Serial.begin(9600);

  xTaskCreate(
    Task1,
    "Task1",
    128,
    NULL,
    1,
    NULL
  );
}

void loop()
{
}