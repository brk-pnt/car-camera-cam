#pragma once

#include "fsm/fsm.hpp"
#include "controller_event_queue/controller_event_queue.hpp"


class Controller
{
private:
protected:
    Fsm m_fsm;
    ControllerEventQueue m_ceq;

    explicit Controller(const Fsm::Transition* table, size_t count, Fsm::StateId initial);

    template <size_t N>
    void start(Event (&storage)[N]);
public:
};

#include "controller/controller.tpp"