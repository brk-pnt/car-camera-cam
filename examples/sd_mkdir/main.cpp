#include <stdio.h>
#include "esp_log.h"
#include "esp_sleep.h"
#include "driver/rtc_io.h"
#include "hal/gpio_types.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "sd/sd.hpp"

SD sd;

static const char* mainTag = "SD MkDir";
extern "C" void app_main() 
{
    ESP_LOGI(mainTag, "Wake Up");

    if(!sd.createDirAndConnect())
    {
        ESP_LOGI(mainTag, "Failed to Create And Connect");
    }
    ESP_LOGI(mainTag, "Create And Connect");
    const uint8_t buf[1] = {1};
    if(!sd.storeBuffer(1, buf))
    {
        ESP_LOGI(mainTag, "Failed to Store Buffer");
    }
    else 
    {
        ESP_LOGI(mainTag, "Store Buffer");
    }
    sd.closeDirAndDisconnect();
    ESP_LOGI(mainTag, "Close And Disconnect");
}