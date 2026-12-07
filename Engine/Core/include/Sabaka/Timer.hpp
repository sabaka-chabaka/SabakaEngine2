#pragma once
#include <cstdint>

namespace Sabaka {

    class Timer {
    public:
        Timer();
        float Tick();

    private:
        int64_t m_frequency = 0;
        int64_t m_last = 0;
    };

}