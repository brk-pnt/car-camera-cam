#include <stdio.h>
#include "esp_log.h"
#include "esp_sleep.h"
#include "driver/rtc_io.h"
#include "hal/gpio_types.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led/led.hpp"

#define PIN_MASK(pin) 1ULL << pin 

#define INT_PIN GPIO_NUM_13
#define LED_PIN GPIO_NUM_33

LED led(LED_PIN);


void hibernate() 
{
    ESP_LOGI("Hibernate", "Going to Sleep");

    esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH,   ESP_PD_OPTION_OFF);
    esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_SLOW_MEM, ESP_PD_OPTION_OFF);
    esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_FAST_MEM, ESP_PD_OPTION_OFF);
    //esp_sleep_pd_config(ESP_PD_DOMAIN_XTAL,         ESP_PD_OPTION_OFF);
    
    esp_sleep_enable_ext1_wakeup(PIN_MASK(INT_PIN), ESP_EXT1_WAKEUP_ANY_HIGH);

    esp_deep_sleep_start();
}

void powerUpHandler()
{
    ESP_LOGI("Power Up", "Power Up");
    hibernate();
}
void wakeUpHandler()
{
    ESP_LOGI("EXT1", "Wake Up");
    // sleep configures pint to RTC IO
    rtc_gpio_deinit(GPIO_NUM_13);
    vTaskDelay(pdMS_TO_TICKS(100));
    hibernate();
}


static const char* mainTag = "Main";
extern "C" void app_main() 
{
    ESP_LOGI(mainTag, "Wake Up");
    /*
    uint32_t causes = esp_sleep_get_wakeup_causes();
    ESP_LOGI(mainTag, "Wakeup Causes = 0x%08lx", (unsigned long)causes);

    if (causes & BIT(ESP_SLEEP_WAKEUP_EXT1))
    {
        wakeUpHandler();
    }
    else
    {
        powerUpHandler();
    }
    */
    led.turnOn();
    vTaskDelay(pdMS_TO_TICKS(5000));
    led.turnOff();
}