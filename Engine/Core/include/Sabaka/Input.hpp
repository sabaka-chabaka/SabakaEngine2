#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace Sabaka {
    enum class Key : uint8_t {
        Backspace = 0x08,
        Tab = 0x09,
        Enter = 0x0D,
        Shift = 0x10,
        Control = 0x11,
        Alt = 0x12,
        Pause = 0x13,
        CapsLock = 0x14,
        Escape = 0x1B,
        Space = 0x20,
        PageUp = 0x21,
        PageDown = 0x22,
        End = 0x23,
        Home = 0x24,
        Left = 0x25,
        Up = 0x26,
        Right = 0x27,
        Down = 0x28,
        PrintScreen = 0x2C,
        Insert = 0x2D,
        Delete = 0x2E,

        Digit0 = '0',
        Digit1 = '1',
        Digit2 = '2',
        Digit3 = '3',
        Digit4 = '4',
        Digit5 = '5',
        Digit6 = '6',
        Digit7 = '7',
        Digit8 = '8',
        Digit9 = '9',

        A = 'A',
        B = 'B',
        C = 'C',
        D = 'D',
        E = 'E',
        F = 'F',
        G = 'G',
        H = 'H',
        I = 'I',
        J = 'J',
        K = 'K',
        L = 'L',
        M = 'M',
        N = 'N',
        O = 'O',
        P = 'P',
        Q = 'Q',
        R = 'R',
        S = 'S',
        T = 'T',
        U = 'U',
        V = 'V',
        W = 'W',
        X = 'X',
        Y = 'Y',
        Z = 'Z',

        LeftWin = 0x5B,
        RightWin = 0x5C,
        Menu = 0x5D,

        Numpad0 = 0x60,
        Numpad1 = 0x61,
        Numpad2 = 0x62,
        Numpad3 = 0x63,
        Numpad4 = 0x64,
        Numpad5 = 0x65,
        Numpad6 = 0x66,
        Numpad7 = 0x67,
        Numpad8 = 0x68,
        Numpad9 = 0x69,
        NumpadMultiply = 0x6A,
        NumpadAdd = 0x6B,
        NumpadSubtract = 0x6D,
        NumpadDecimal = 0x6E,
        NumpadDivide = 0x6F,

        F1 = 0x70,
        F2 = 0x71,
        F3 = 0x72,
        F4 = 0x73,
        F5 = 0x74,
        F6 = 0x75,
        F7 = 0x76,
        F8 = 0x77,
        F9 = 0x78,
        F10 = 0x79,
        F11 = 0x7A,
        F12 = 0x7B,

        NumLock = 0x90,
        ScrollLock = 0x91,

        LeftShift = 0xA0,
        RightShift = 0xA1,
        LeftControl = 0xA2,
        RightControl = 0xA3,
        LeftAlt = 0xA4,
        RightAlt = 0xA5,

        Semicolon = 0xBA,
        Equals = 0xBB,
        Comma = 0xBC,
        Minus = 0xBD,
        Period = 0xBE,
        Slash = 0xBF,
        Grave = 0xC0,
        LeftBracket = 0xDB,
        Backslash = 0xDC,
        RightBracket = 0xDD,
        Apostrophe = 0xDE,
    };

    enum class MouseButton : uint8_t {
        Left = 0,
        Right = 1,
        Middle = 2,
    };

    class Input {
    public:
        void NewFrame();
        void ProcessRawInput(void* rawInputHandle);
        void ReleaseAll();

        bool IsKeyDown(Key key) const { return m_keys[static_cast<size_t>(key)]; }
        bool WasKeyPressed(Key key) const {
            const auto i = static_cast<size_t>(key);
            return m_keys[i] && !m_prevKeys[i];
        }
        bool WasKeyReleased(Key key) const {
            const auto i = static_cast<size_t>(key);
            return !m_keys[i] && m_prevKeys[i];
        }

        bool IsMouseDown(MouseButton button) const { return m_mouse[static_cast<size_t>(button)]; }
        bool WasMousePressed(MouseButton button) const {
            const auto i = static_cast<size_t>(button);
            return m_mouse[i] && !m_prevMouse[i];
        }
        bool WasMouseReleased(MouseButton button) const {
            const auto i = static_cast<size_t>(button);
            return !m_mouse[i] && m_prevMouse[i];
        }

        float MouseDeltaX() const { return m_deltaX; }
        float MouseDeltaY() const { return m_deltaY; }
        float WheelDelta() const { return m_wheel; }

    private:
        std::array<bool, 256> m_keys{};
        std::array<bool, 256> m_prevKeys{};
        std::array<bool, 3> m_mouse{};
        std::array<bool, 3> m_prevMouse{};

        float m_deltaX = 0.0f;
        float m_deltaY = 0.0f;
        float m_wheel = 0.0f;
    };
}