#pragma once

#include <cstddef>
#include <cstdint>

#include "event/event.hpp"

class Fsm
{
public:
    using StateId = uint8_t;

    struct Transition
    {
        StateId src;
        Signal sig;
        StateId dst;
    };

    struct Result
    {
        bool changed;
        StateId from;
        StateId to;
    };

private:
    const Transition* m_table;
    size_t m_count;
    StateId m_current;

public:

    Fsm(const Transition* table, size_t count, StateId initial);
    Result dispatch(const Event& e);
    constexpr StateId state() const { return m_current; }
};