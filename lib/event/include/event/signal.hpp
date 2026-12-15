#pragma once

#include <cstdint>

enum class Signal : uint16_t
{
    START,
    STOP,
    UPDATE_FW,
    UPDATE_DONE,
    UPDATE_FAILED
};