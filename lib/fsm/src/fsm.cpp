#include <cstddef>

#include "fsm/fsm.hpp"

Fsm::Fsm(const Transition* table, size_t count, StateId initial)
    : m_table{table}
    , m_count{count}
    , m_current{initial}
{}
Fsm::Result Fsm::dispatch(const Event& e)
{
    for(size_t i = 0; i < m_count; ++i)
    {
        const Transition& transition = m_table[i];
        if((transition.src == m_current) && (transition.sig == e.sig))
        {
            StateId old = m_current;
            m_current = transition.dst;
            return { .changed   = true,
                     .from      = old,
                     .to        = transition.dst};
        }
    }
    return { .changed   = false,
             .from      = m_current,
             .to        = m_current};
}
