#include "PlayerUtil.h"

#include "PhysicsUtil.h"
#include "../../Core/Engine.h"
#include "../Scene/ECS/Components/PlayerCharacterComponent.h"

namespace Kita {
    void PlayerUtil::setPosition(const Entity playerEntity, const glm::vec3& pos) {
        auto& p = playerEntity.getComponent<PlayerCharacterComponent>().properties;

        p.character->SetPosition(PhysicsUtil::GLMToJPHRVec3(pos));
        p.character->SetLinearVelocity(JPH::Vec3::sZero());
        p.desiredVelocity = JPH::Vec3::sZero();
        p.hasPosition = false;
    }
} // Kita
