#pragma once
#include "../Core/DllTemplate.h"
#include <Jolt/Jolt.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Collision/Shape/MeshShape.h>
#include <glm/gtx/quaternion.hpp>

#include "BodyActivationListener.h"
#include "BroadPhaseLayer.h"
#include "ContactListener.h"
#include "ObjectLayerPairFilter.h"
#include "ObjectLayerVsBroadPhaseLayerFilter.h"
#include "../Assets/Mesh.h"
#include "../Renderer/Scene/ECS/Entity.h"

namespace Kita {
    class KITAENGINE_API PhysicsManager {
    public:
        JPH::BodyID createBody(const JPH::BodyCreationSettings& creationSettings, JPH::EActivation activate);
        JPH::BodyID createBody(Entity rootEntity, JPH::EMotionType motionType, PhysicsLayers::Layers layer, JPH::EActivation activate);
        JPH::BodyID changeMotionType(Entity rootEntity, JPH::BodyID bodyID, JPH::EMotionType motionType, PhysicsLayers::Layers layer, JPH::EActivation activate);
        void setPosition(JPH::BodyID id, const glm::vec3& position, bool zeroVelocity = true);
        glm::vec3 getPosition(JPH::BodyID id) const;
        glm::mat4 getModelMatrix(JPH::BodyID id) const;
        void addBodies(std::vector<JPH::BodyID>& ids, JPH::EActivation activation);
        void removeBody(JPH::BodyID id);
        void removeBodies(std::vector<JPH::BodyID>& ids);
        void destroyBody(JPH::BodyID id);
        bool isBodyActive(JPH::BodyID id) const;
        void activateBody(JPH::BodyID id);
        void deactivateBody(JPH::BodyID id);
        JPH::PhysicsSystem& getPhysicsSystem() const;
        JPH::TempAllocatorImpl& getTempAllocator() const;
        float getInterpolationAlpha() const;
        glm::mat4 getInterpolatedModelMatrix(JPH::BodyID id) const;

    private:
        friend class Engine;

        void init();
        void update();
        void exit();

        static void TraceImpl(const char* inFMT, ...);
        static bool AssertFailedImpl(const char* inExpression, const char* inMessage, const char* inFile, JPH::uint inLine);
        JPH::ShapeSettings::ShapeResult createMeshShapeSettings(const Mesh& mesh);
        JPH::ShapeSettings::ShapeResult createConvexHullShape(const Mesh& mesh);
        JPH::Shape::ShapeResult createCompoundShape(Entity rootEntity, const glm::mat4& rootWorldMatrix, JPH::EMotionType motionType);
        void capturePreviousStates();

        std::unique_ptr<JPH::TempAllocatorImpl> m_tempAllocator;
        std::unique_ptr<JPH::JobSystemThreadPool> m_jobSystemThreadPool;
        std::unique_ptr<BroadPhaseLayer> m_broadPhaseLayer;
        std::unique_ptr<ObjectLayerVsBroadPhaseLayerFilter> m_objectVsBroadPhaseLayerFilter;
        std::unique_ptr<ObjectLayerPairFilter> m_objectLayerPairFilter;
        std::unique_ptr<JPH::PhysicsSystem> m_physicsSystem;
        std::unique_ptr<BodyActivationListener> m_bodyActivationListener;
        std::unique_ptr<ContactListener> m_contactListener;

        struct BodyState {
            glm::vec3 position;
            glm::quat rotation;
        };

        std::unordered_map<uint32_t, BodyState> m_prevStates;

        static constexpr JPH::uint MAX_BODIES = 16384;
        static constexpr JPH::uint NUM_BODY_MUTEXES = 0;
        static constexpr JPH::uint MAX_BODY_PAIRS = 65536;
        static constexpr JPH::uint MAX_CONTACT_CONSTRAINS = 20480;

        static constexpr double FIXED_DELTA_TIME = 1.0f / 60.0f;
        static constexpr int COLLISION_STEPS = 1;
        static constexpr double MAX_ACCOMULATED_TIME = FIXED_DELTA_TIME * 3.0;

        double m_accomulator = 0.0f;
    };
} // Kita
