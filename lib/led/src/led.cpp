#include <driver/gpio.h>
#include <cstdint>

#include "led/led.hpp"

#define TAG "LED"

#define PIN_MASK(pin) 1ULL << pin

LED::LED(const uint8_t pin)
{
    pinNumber = static_cast<gpio_num_t>(pin);
    gpio_config_t pin_config = {
        .pin_bit_mask = PIN_MASK(pin),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&pin_config);
}
void LED::turnOn()
{
    gpio_set_level(pinNumber, 0);
}
void LED::turnOff()
{
    gpio_set_level(pinNumber, 1);
}

#undef TAG