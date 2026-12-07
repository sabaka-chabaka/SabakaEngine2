#include <Sabaka/Log.hpp>

namespace Sabaka {
    void InitLog() {
        spdlog::set_pattern("[%H:%M:%S] [%^%l%$] %v");
        spdlog::set_level(spdlog::level::trace);
    }
}