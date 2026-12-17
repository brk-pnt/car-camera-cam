#pragma once

#include <atomic>
#include <optional>

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

#include "event/event.hpp"


class ControllerEventQueue
{
private:
    //uint8_t m_storage[ QUEUE_LENGTH * sizeof(Event) ];
    StaticQueue_t m_queueBuffer;
    QueueHandle_t m_queue{nullptr};
    std::atomic<uint32_t> m_dropCount{0};

    static constexpr uint16_t k_ceq_post_max_attempts = 10;
public:
    ~ControllerEventQueue();

    void start(const uint8_t, uint8_t*);

    void post(const Event e);
    std::optional<Event> get();
};
