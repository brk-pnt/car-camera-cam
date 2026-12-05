#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "led/led.hpp"
#include "config/default.cfg.h"

LED led(LED_PIN);

static const char* mainTag = "Blink";
extern "C" void app_main() 
{
    ESP_LOGI(mainTag, "Wake Up");
    while(1)
    {
        led.turnOn();
        ESP_LOGI(mainTag, "Turn ON");
        vTaskDelay(pdMS_TO_TICKS(5000));
        led.turnOff();
        ESP_LOGI(mainTag, "Turn OFF");
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}