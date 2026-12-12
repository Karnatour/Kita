#pragma once
#include <glad/glad.h>

#include "../../DebugScope.h"

namespace Kita {
    class GLDebugScope : public DebugScope {
    public:
        ~GLDebugScope() override {
            glPopDebugGroup();
        }

        void scope(const std::string_view name) override {
            glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 0, static_cast<GLsizei>(name.size()), name.data());
        };
    };
} // Kita
