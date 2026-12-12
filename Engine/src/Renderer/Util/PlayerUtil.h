#pragma once
#include "../../Core/DllTemplate.h"

namespace Kita {
    class Entity;

    class KITAENGINE_API PlayerUtil {
    public:
        static void setPosition(Entity playerEntity, const glm::vec3& pos);
    };
} // Kita
