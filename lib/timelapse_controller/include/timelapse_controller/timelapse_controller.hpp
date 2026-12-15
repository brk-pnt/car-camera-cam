#pragma once
#include <cstdint>

#include "controller/controller.hpp"
using StateId = uint8_t;

class TimelapseController : public Controller
{
private:
    enum : StateId
    {
        IDLE,
        RUNNING
    };

public:

};