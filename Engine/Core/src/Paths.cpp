#include <Sabaka/Paths.hpp>

#include <string>
#include <windows.h>

namespace Sabaka {

    std::filesystem::path ExecutableDirectory() {
        std::wstring buffer(MAX_PATH, L'\0');

        while (true) {
            const DWORD length = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
            if (length == 0) {
                return std::filesystem::current_path();
            }
            if (length < buffer.size()) {
                buffer.resize(length);
                break;
            }
            buffer.resize(buffer.size() * 2);
        }

        return std::filesystem::path(buffer).parent_path();
    }

}