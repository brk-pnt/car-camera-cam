#pragma once
#include <cstdint>

#include "controller/controller.hpp"
#include "event/signal.hpp"
#include "fsm/fsm.hpp"

class TimelapseController : public Controller
{
private:
    enum : Fsm::StateId
    {
        IDLE,
        RUNNING
    };
    static constexpr Fsm::Transition s_table[] = {{.src = IDLE,     .sig = Signal::START,   .dst = RUNNING},
                                                  {.src = RUNNING,  .sig = Signal::STOP,    .dst = IDLE}};

    static constexpr uint8_t k_ceq_len = 5;
    Event m_ceq_storage[k_ceq_len] = {};
public:
    explicit TimelapseController();
};
