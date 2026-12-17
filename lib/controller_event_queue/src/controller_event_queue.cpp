#include <cstddef>

#include "controller_event_queue/controller_event_queue.hpp"


void ControllerEventQueue::start(const uint8_t len, uint8_t* storage)
{
    m_queue = xQueueCreateStatic(len,
                                 sizeof(Event),
                                 storage,
                                 &m_queueBuffer);
}


ControllerEventQueue::~ControllerEventQueue()
{
    if(m_queue == nullptr) { return; }
    vQueueDelete(m_queue);
}


void ControllerEventQueue::post(const Event e)
{
    if(m_queue == nullptr) 
    {
        m_dropCount.fetch_add(1, std::memory_order_relaxed);
        return;
    }
    for (size_t i = 0; i < k_ceq_post_max_attempts; ++i)
    {
        if (xQueueSend(m_queue, &e, 0) == pdTRUE) return;
        Event old;
        if (xQueueReceive(m_queue, &old, 0) == pdTRUE) m_dropCount.fetch_add(1, std::memory_order_relaxed);
    }
    m_dropCount.fetch_add(1, std::memory_order_relaxed);
    //TODO: watermark ?
    // uxQueueMessagesWaiting
}


std::optional<Event> ControllerEventQueue::get()
{
    if(m_queue == nullptr) { return std::nullopt;; }

    Event retEvent;
    BaseType_t retVal = xQueueReceive(m_queue, &retEvent, portMAX_DELAY);
    if(retVal == pdTRUE)
    {
        return retEvent;
    }

    return std::nullopt;
}