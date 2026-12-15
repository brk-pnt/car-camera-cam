#pragma once

#include <cstdint>
#include <type_traits>

#include "event/signal.hpp"


struct Event
{
    uint32_t param;
    Signal sig;
};

static_assert(std::is_trivially_copyable_v<Event>);
static_assert(sizeof(Event) <= 8);