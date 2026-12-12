#pragma once
#include "Event.h"

namespace Kita {
    class ViewportResized final : public Event {
    public:
        explicit ViewportResized(std::pair<int,int> resolution);
        ViewportResized(int width, int height);
        std::pair<int, int> getResolution() const;

    private:
        int m_width, m_height;
    };
} // Kita
