#pragma once
#include "DllTemplate.h"
#include <chrono>

namespace Kita {
    class KITAENGINE_API Time {
    public:
        static void updateDeltaTime(std::chrono::time_point<std::chrono::steady_clock> currentFrameTime);
        static double getDeltaTime();
        static std::chrono::time_point<std::chrono::steady_clock> getLastFrameTime();
        static double getElapsedTime();
        static size_t getElapsedFrames();

    private:
        static inline std::chrono::duration<double> m_deltaTime = {};
        static inline std::chrono::time_point<std::chrono::steady_clock> m_startTime = std::chrono::steady_clock::now();
        static inline std::chrono::time_point<std::chrono::steady_clock> m_lastFrameTime = m_startTime;
        static inline size_t m_frame = 0;
    };
} // Kita
