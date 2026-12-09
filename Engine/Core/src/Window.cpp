#include <Sabaka/Window.hpp>
#include <Sabaka/Input.hpp>
#include <Sabaka/Log.hpp>

#include <windows.h>

namespace Sabaka {
    namespace {
        constexpr wchar_t kClassName[] = L"SabakaWindowClass";
        constexpr USHORT kUsagePageGeneric = 0x01;
        constexpr USHORT kUsageMouse = 0x02;
        constexpr USHORT kUsageKeyboard = 0x06;

        LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
            if (msg == WM_NCCREATE) {
                const auto *cs = reinterpret_cast<const CREATESTRUCTW *>(lParam);
                SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
                return DefWindowProcW(hwnd, msg, wParam, lParam);
            }

            auto *window = reinterpret_cast<Window *>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

            switch (msg) {
                case WM_SIZE:
                    if (window && wParam != SIZE_MINIMIZED) {
                        window->OnResize(LOWORD(lParam), HIWORD(lParam));
                    }
                    return 0;
                case WM_INPUT:
                    if (window) {
                        window->OnRawInput(reinterpret_cast<void *>(lParam));
                    }
                    break;
                case WM_KILLFOCUS:
                    if (window) {
                        window->OnFocusLost();
                    }
                    break;
                case WM_DESTROY:
                    PostQuitMessage(0);
                    return 0;
                default:
                    break;
            }

            return DefWindowProcW(hwnd, msg, wParam, lParam);
        }
    }

    Window::~Window() {
        m_input = nullptr;
        SetCursorCaptured(false);

        if (m_hwnd) {
            DestroyWindow(static_cast<HWND>(m_hwnd));
            m_hwnd = nullptr;
        }
    }

    bool Window::Create(const std::wstring &title, uint32_t width, uint32_t height) {
        HINSTANCE instance = GetModuleHandleW(nullptr);

        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = WndProc;
        wc.hInstance = instance;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = kClassName;

        if (!RegisterClassExW(&wc)) {
            spdlog::error("RegisterClassExW failed: {}", GetLastError());
            return false;
        }

        constexpr DWORD style = WS_OVERLAPPEDWINDOW;
        RECT rect{0, 0, static_cast<LONG>(width), static_cast<LONG>(height)};
        AdjustWindowRect(&rect, style, FALSE);

        HWND hwnd = CreateWindowExW(
            0, kClassName, title.c_str(), style,
            CW_USEDEFAULT, CW_USEDEFAULT,
            rect.right - rect.left, rect.bottom - rect.top,
            nullptr, nullptr, instance, this);

        if (!hwnd) {
            spdlog::error("CreateWindowExW failed: {}", GetLastError());
            return false;
        }

        m_hwnd = hwnd;
        m_width = width;
        m_height = height;

        ShowWindow(hwnd, SW_SHOW);
        spdlog::info("Window created: {}x{}", width, height);
        return true;
    }

    bool Window::PollEvents() {
        MSG msg{};
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                return false;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        return true;
    }

    void Window::AttachInput(Input *input) {
        m_input = input;

        RAWINPUTDEVICE devices[2]{};
        devices[0].usUsagePage = kUsagePageGeneric;
        devices[0].usUsage = kUsageMouse;
        devices[0].hwndTarget = static_cast<HWND>(m_hwnd);
        devices[1].usUsagePage = kUsagePageGeneric;
        devices[1].usUsage = kUsageKeyboard;
        devices[1].hwndTarget = static_cast<HWND>(m_hwnd);

        if (!RegisterRawInputDevices(devices, 2, sizeof(RAWINPUTDEVICE))) {
            spdlog::error("RegisterRawInputDevices failed: {}", GetLastError());
        }
    }

    void Window::SetCursorCaptured(bool captured) {
        if (captured == m_cursorCaptured || !m_hwnd) {
            return;
        }

        if (captured) {
            POINT point{};
            GetCursorPos(&point);
            const RECT clip{point.x, point.y, point.x + 1, point.y + 1};
            ClipCursor(&clip);
            while (ShowCursor(FALSE) >= 0) {
            }
        } else {
            ClipCursor(nullptr);
            while (ShowCursor(TRUE) < 0) {
            }
        }

        m_cursorCaptured = captured;
    }

    bool Window::IsCursorOverClient() const {
        HWND hwnd = static_cast<HWND>(m_hwnd);
        POINT point{};
        if (!hwnd || !GetCursorPos(&point) || !ScreenToClient(hwnd, &point)) {
            return false;
        }

        RECT rect{};
        GetClientRect(hwnd, &rect);
        return PtInRect(&rect, point) != FALSE;
    }

    void Window::OnResize(uint32_t width, uint32_t height) {
        if (width == 0 || height == 0) {
            return;
        }
        m_width = width;
        m_height = height;
        m_resized = true;
    }

    bool Window::ConsumeResize() {
        const bool resized = m_resized;
        m_resized = false;
        return resized;
    }

    void Window::OnRawInput(void *rawInputHandle) {
        if (m_input) {
            m_input->ProcessRawInput(rawInputHandle);
        }
    }

    void Window::OnFocusLost() {
        if (m_input) {
            m_input->ReleaseAll();
        }
        SetCursorCaptured(false);
    }
}
