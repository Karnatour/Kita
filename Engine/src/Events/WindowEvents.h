#pragma once
#include "../Core/DllTemplate.h"
#include "Event.h"

namespace Kita {
    class KITAENGINE_API WindowMoved final : public Event {
    public:
        WindowMoved(int x, int y);
        std::pair<int, int> getPosition() const;

        int m_x, m_y;
    };

    class KITAENGINE_API WindowResized final : public Event {
    public:
        WindowResized(int width, int height);
        std::pair<int, int> getSize() const;

    private:
        int m_width, m_height;
    };

    class KITAENGINE_API WindowClosed final : public Event {
    };

    class KITAENGINE_API WindowChangedFocus final : public Event {
    public:
        explicit WindowChangedFocus(bool isFocused);
        bool isFocused() const;

    private:
        bool m_isFocused;
    };

    class KITAENGINE_API FrameBufferResized final : public Event {
    public:
        FrameBufferResized(int width, int height);
        std::pair<int, int> getResolution() const;

    private:
        int m_width, m_height;
    };
} // Kita
