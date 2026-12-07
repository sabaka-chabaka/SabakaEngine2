#pragma once
#include <cstdint>
#include <string>

namespace Sabaka {

    class Window {
    public:
        Window() = default;
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        bool Create(const std::wstring& title, uint32_t width, uint32_t height);
        bool PollEvents();

        void OnResize(uint32_t width, uint32_t height);
        bool ConsumeResize();

        void* NativeHandle() const { return m_hwnd; }
        uint32_t Width() const { return m_width; }
        uint32_t Height() const { return m_height; }

    private:
        void* m_hwnd = nullptr;
        uint32_t m_width = 0;
        uint32_t m_height = 0;
        bool m_resized = false;
    };

}