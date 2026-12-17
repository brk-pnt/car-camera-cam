#include <iterator>

#include "timelapse_controller/timelapse_controller.hpp"

TimelapseController::TimelapseController()
    : Controller(s_table, std::size(s_table), IDLE)
    {
        start(m_ceq_storage);
    }
