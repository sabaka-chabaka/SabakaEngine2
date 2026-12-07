#include <Sabaka/Window.hpp>
#include <Sabaka/Log.hpp>

#include <windows.h>

namespace Sabaka {

namespace {

constexpr wchar_t kClassName[] = L"SabakaWindowClass";

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_NCCREATE) {
        const auto* cs = reinterpret_cast<const CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    auto* window = reinterpret_cast<Window*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

    switch (msg) {
    case WM_SIZE:
        if (window && wParam != SIZE_MINIMIZED) {
            window->OnResize(LOWORD(lParam), HIWORD(lParam));
        }
        return 0;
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
    if (m_hwnd) {
        DestroyWindow(static_cast<HWND>(m_hwnd));
        m_hwnd = nullptr;
    }
}

bool Window::Create(const std::wstring& title, uint32_t width, uint32_t height) {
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

}