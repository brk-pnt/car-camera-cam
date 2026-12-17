#include "controller/controller.hpp"

Controller::Controller(const Fsm::Transition* table, size_t count, Fsm::StateId initial)
    : m_fsm{table, count, initial}
    {}

