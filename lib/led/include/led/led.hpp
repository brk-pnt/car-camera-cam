#pragma once
#include <cstdint>
#include "driver/gpio.h"

class LED
{
    private:
        gpio_num_t pinNumber;
    public:
        explicit LED(const uint8_t);
        void turnOn();
        void turnOff();
};