#include "Time.h"

namespace Kita {
    void Time::updateDeltaTime(const std::chrono::time_point<std::chrono::steady_clock> currentFrameTime) {
        m_deltaTime = currentFrameTime - m_lastFrameTime;
        m_lastFrameTime = currentFrameTime;
        m_frame = m_frame + 1;
    }

    std::chrono::time_point<std::chrono::steady_clock> Time::getLastFrameTime() {
        return m_lastFrameTime;
    }

    double Time::getElapsedTime() {
        const auto now = std::chrono::steady_clock::now();
        const std::chrono::duration<double> elapsed = now - m_startTime;
        return elapsed.count();
    }

    size_t Time::getElapsedFrames() {
        return m_frame;
    }

    double Time::getDeltaTime() {
        return m_deltaTime.count();
    }
} // Kita