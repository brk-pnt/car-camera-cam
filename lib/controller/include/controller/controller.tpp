template <size_t N>
void Controller::start(Event (&storage)[N]) 
{
    m_ceq.start(N, reinterpret_cast<uint8_t*>(storage));
}