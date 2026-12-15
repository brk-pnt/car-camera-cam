#include <stdio.h>
#include "esp_log.h"
#include "esp_sleep.h"
#include "driver/rtc_io.h"
#include "hal/gpio_types.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "timelapse_controller/timelapse_controller.hpp"



static const char* mainTag = "Main";
extern "C" void app_main() 
{
    ESP_LOGI(mainTag, "Wake Up");
    //TimelapseController ts();
}