#include <../../Core/include/Sabaka/Input.hpp>

#include <windows.h>

namespace Sabaka {

    void Input::NewFrame() {
        m_prevKeys = m_keys;
        m_prevMouse = m_mouse;
        m_deltaX = 0.0f;
        m_deltaY = 0.0f;
        m_wheel = 0.0f;
    }

    void Input::ReleaseAll() {
        m_keys.fill(false);
        m_mouse.fill(false);
    }

    void Input::ProcessRawInput(void* rawInputHandle) {
        RAWINPUT raw{};
        UINT size = sizeof(raw);

        const UINT copied = GetRawInputData(
            static_cast<HRAWINPUT>(rawInputHandle), RID_INPUT, &raw, &size, sizeof(RAWINPUTHEADER));
        if (copied == static_cast<UINT>(-1)) {
            return;
        }

        if (raw.header.dwType == RIM_TYPEKEYBOARD) {
            const RAWKEYBOARD& keyboard = raw.data.keyboard;
            if (keyboard.VKey == 0 || keyboard.VKey >= 255) {
                return;
            }

            const bool down = (keyboard.Flags & RI_KEY_BREAK) == 0;
            const bool extended = (keyboard.Flags & RI_KEY_E0) != 0;

            m_keys[keyboard.VKey] = down;

            switch (keyboard.VKey) {
                case VK_SHIFT: {
                    const UINT specific = MapVirtualKeyW(keyboard.MakeCode, MAPVK_VSC_TO_VK_EX);
                    if (specific == VK_LSHIFT || specific == VK_RSHIFT) {
                        m_keys[specific] = down;
                    }
                    break;
                }
                case VK_CONTROL:
                    m_keys[extended ? VK_RCONTROL : VK_LCONTROL] = down;
                    break;
                case VK_MENU:
                    m_keys[extended ? VK_RMENU : VK_LMENU] = down;
                    break;
                default:
                    break;
            }
            return;
        }

        if (raw.header.dwType == RIM_TYPEMOUSE) {
            const RAWMOUSE& mouse = raw.data.mouse;

            if ((mouse.usFlags & MOUSE_MOVE_ABSOLUTE) == 0) {
                m_deltaX += static_cast<float>(mouse.lLastX);
                m_deltaY += static_cast<float>(mouse.lLastY);
            }

            const USHORT flags = mouse.usButtonFlags;
            if (flags & RI_MOUSE_LEFT_BUTTON_DOWN) m_mouse[0] = true;
            if (flags & RI_MOUSE_LEFT_BUTTON_UP) m_mouse[0] = false;
            if (flags & RI_MOUSE_RIGHT_BUTTON_DOWN) m_mouse[1] = true;
            if (flags & RI_MOUSE_RIGHT_BUTTON_UP) m_mouse[1] = false;
            if (flags & RI_MOUSE_MIDDLE_BUTTON_DOWN) m_mouse[2] = true;
            if (flags & RI_MOUSE_MIDDLE_BUTTON_UP) m_mouse[2] = false;

            if (flags & RI_MOUSE_WHEEL) {
                m_wheel += static_cast<float>(static_cast<SHORT>(mouse.usButtonData)) / static_cast<float>(WHEEL_DELTA);
            }
        }
    }

}