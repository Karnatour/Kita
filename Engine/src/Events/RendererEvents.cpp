#include "RendererEvents.h"

namespace Kita {
    ViewportResized::ViewportResized(const std::pair<int, int> resolution) :
        m_width(resolution.first), m_height(resolution.second) {
    }

    ViewportResized::ViewportResized(const int width, const int height) :
        m_width(width), m_height(height) {
    }

    std::pair<int, int> ViewportResized::getResolution() const {
        return std::make_pair(m_width, m_height);
    }
} // Kita
