#pragma once
#include <glm/vec3.hpp>
#include <Jolt/Jolt.h>
#include <Jolt/Physics/Character/CharacterVirtual.h>
#include "../../../../Physics/PlayerContactListener.h"

namespace Kita {
    struct PlayerCharacterProperties {
        glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
        glm::vec3 prevPosition = glm::vec3(0.0f, 0.0f, 0.0f);

        //Physical Properties
        float mass = 70.0f; // Kg
        float maxStrength = 650.0f; // N

        //Movement
        bool allowControlWhileInAir = true;
        float speed = 5.0f;
        float jumpSpeed = 3.0f;
        float bobTime = 0.0f;
        float bobAmount = 0.0f;

        //Size
        float heightStanding = 1.0f;
        float radiusStanding = 0.3f;
        float heightCrouching = 0.5f;
        float radiusCrouching = 0.3f;
        float innerShapeFraction = 0.9f;

        //Camera
        float eyeOffset = 0.1f;

        //JPH Internal shouldn't be changed by user
        JPH::Vec3 desiredVelocity = JPH::Vec3::sZero();
        JPH::Vec3 controlInput = JPH::Vec3::sZero();
        bool allowSliding = false;
        bool hasPosition = false;
        bool isCurrentlySprinting = false;
        bool isCurrentlyJumping = false;
        bool isSwitchingStance = false;
        bool wasSwitchingStance = false;
        JPH::Ref<JPH::CharacterVirtual> character;
        JPH::Ref<JPH::Shape> currentShape;

        JPH::RefConst<JPH::Shape> standingShape;
        JPH::RefConst<JPH::Shape> crouchingShape;
        JPH::RefConst<JPH::Shape> innerCrouchingShape;
        JPH::RefConst<JPH::Shape> innerStandingShape;

        std::unique_ptr<PlayerContactListener> contactListener;
    };
} // Kita
