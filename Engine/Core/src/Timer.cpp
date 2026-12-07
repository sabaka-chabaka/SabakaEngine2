#include <Sabaka/Timer.hpp>

#include <algorithm>
#include <windows.h>

namespace Sabaka {

    Timer::Timer() {
        LARGE_INTEGER frequency;
        LARGE_INTEGER counter;
        QueryPerformanceFrequency(&frequency);
        QueryPerformanceCounter(&counter);
        m_frequency = frequency.QuadPart;
        m_last = counter.QuadPart;
    }

    float Timer::Tick() {
        LARGE_INTEGER counter;
        QueryPerformanceCounter(&counter);

        const double delta = static_cast<double>(counter.QuadPart - m_last) / static_cast<double>(m_frequency);
        m_last = counter.QuadPart;

        return static_cast<float>(std::min(delta, 0.25));
    }

}