#include "PhysicsManager.h"

#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSettings.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Body/BodyActivationListener.h>
#include <Jolt/Physics/Collision/Shape/MeshShape.h>
#include <Jolt/Physics/Collision/Shape/StaticCompoundShape.h>
#include <Jolt/Physics/Collision/Shape/ConvexHullShape.h>
#include <Jolt/Physics/Collision/Shape/ScaledShape.h>

#include "../Core/Engine.h"
#include "../Core/Time.h"
#include "../Events/EventManager.h"
#include "../Events/PhysicsManagerEvents.h"
#include "../Renderer/Scene/ECS/Components/TransformationComponent.h"
#include "../Renderer/Util/MeshUtil.h"
#include "../Renderer/Util/PhysicsUtil.h"
#include "../Renderer/Util/TransformationUtil.h"

namespace Kita {
    JPH::BodyID PhysicsManager::createBody(const JPH::BodyCreationSettings& creationSettings, const JPH::EActivation activate) {
        return m_physicsSystem->GetBodyInterface().CreateAndAddBody(creationSettings, activate);
    }

    JPH::BodyID PhysicsManager::createBody(const Entity rootEntity, const JPH::EMotionType motionType, const PhysicsLayers::Layers layer, const JPH::EActivation activate) {
        const glm::mat4 rootWorldMatrix = rootEntity.getComponent<TransformationComponent>().worldModel;

        const JPH::Shape::ShapeResult result = createCompoundShape(rootEntity, rootWorldMatrix, motionType);

        if (result.HasError()) {
            KITA_ENGINE_ERROR("[PhysicsManager] Unable to create Shape, error: {}", result.GetError());
            return JPH::BodyID(JPH::BodyID::cInvalidBodyID);
        }

        const auto decomposedRoot = TransformationUtil::decompose(rootWorldMatrix);

        JPH::ShapeRefC finalShape = result.Get();

        constexpr float kScaleEpsilon = 1e-4f;
        if (glm::any(glm::greaterThan(glm::abs(decomposedRoot.scale - glm::vec3(1.0f)), glm::vec3(kScaleEpsilon)))) {
            JPH::ScaledShapeSettings scaledSettings(finalShape, PhysicsUtil::GLMToJPHVec3(decomposedRoot.scale));
            const auto scaledResult = scaledSettings.Create();
            if (scaledResult.HasError()) {
                KITA_ENGINE_ERROR("[PhysicsManager] Failed to scale root shape: {}", scaledResult.GetError());
                return JPH::BodyID(JPH::BodyID::cInvalidBodyID);
            }
            finalShape = scaledResult.Get();
        }

        const auto creationSettings = JPH::BodyCreationSettings(finalShape, PhysicsUtil::GLMToJPHRVec3(decomposedRoot.position), PhysicsUtil::GLMToJPHQuat(decomposedRoot.rotation), motionType, static_cast<JPH::ObjectLayer>(layer));

        return createBody(creationSettings, activate);
    }

    JPH::BodyID PhysicsManager::changeMotionType(const Entity rootEntity, const JPH::BodyID bodyID, const JPH::EMotionType motionType, const PhysicsLayers::Layers layer, const JPH::EActivation activate) {
        if (m_physicsSystem->GetBodyInterface().GetMotionType(bodyID) == motionType) {
            return bodyID;
        }

        const JPH::BodyID newBodyID = createBody(rootEntity, motionType, layer, activate);
        if (newBodyID.IsInvalid()) {
            KITA_ENGINE_ERROR("[PhysicsManager] Failed to create body for new motion type, keeping existing body");
            return bodyID;
        }

        m_physicsSystem->GetBodyInterface().RemoveBody(bodyID);
        m_physicsSystem->GetBodyInterface().DestroyBody(bodyID);

        return newBodyID;
    }

    void PhysicsManager::setPosition(const JPH::BodyID id, const glm::vec3& position, const bool zeroVelocity) {
        m_physicsSystem->GetBodyInterface().SetPosition(id, PhysicsUtil::GLMToJPHRVec3(position), JPH::EActivation::Activate);
        if (zeroVelocity) {
            m_physicsSystem->GetBodyInterface().SetLinearAndAngularVelocity(id, JPH::Vec3::sZero(), JPH::Vec3::sZero());
        }
    }

    glm::vec3 PhysicsManager::getPosition(const JPH::BodyID id) const {
        const JPH::RVec3 joltPos = m_physicsSystem->GetBodyInterface().GetPosition(id);
        return PhysicsUtil::JPHToGLMVec3(joltPos);
    }

    glm::mat4 PhysicsManager::getModelMatrix(const JPH::BodyID id) const {
        return PhysicsUtil::JPHToGLMMat4(m_physicsSystem->GetBodyInterface().GetWorldTransform(id));
    }

    void PhysicsManager::addBodies(std::vector<JPH::BodyID>& ids, const JPH::EActivation activation) {
        if (ids.empty()) {
            return;
        }

        auto& bodyInterface = m_physicsSystem->GetBodyInterface();
        const int count = static_cast<int>(ids.size());

        const JPH::BodyInterface::AddState state = bodyInterface.AddBodiesPrepare(ids.data(), count);
        bodyInterface.AddBodiesFinalize(ids.data(), count, state, activation);
    }

    void PhysicsManager::removeBody(const JPH::BodyID id) {
        m_physicsSystem->GetBodyInterface().RemoveBody(id);
    }

    void PhysicsManager::removeBodies(std::vector<JPH::BodyID>& ids) {
        if (ids.empty()) {
            return;
        };

        m_physicsSystem->GetBodyInterface().RemoveBodies(ids.data(), static_cast<int>(ids.size()));
    }

    void PhysicsManager::destroyBody(const JPH::BodyID id) {
        m_physicsSystem->GetBodyInterface().DestroyBody(id);
    }

    bool PhysicsManager::isBodyActive(const JPH::BodyID id) const {
        return m_physicsSystem->GetBodyInterface().IsActive(id);
    }

    void PhysicsManager::activateBody(const JPH::BodyID id) {
        m_physicsSystem->GetBodyInterface().ActivateBody(id);
    }

    void PhysicsManager::deactivateBody(const JPH::BodyID id) {
        m_physicsSystem->GetBodyInterface().DeactivateBody(id);
    }

    JPH::PhysicsSystem& PhysicsManager::getPhysicsSystem() const {
        return *m_physicsSystem;
    }

    JPH::TempAllocatorImpl& PhysicsManager::getTempAllocator() const {
        return *m_tempAllocator;
    }

    float PhysicsManager::getInterpolationAlpha() const {
        return static_cast<float>(m_accomulator / FIXED_DELTA_TIME);
    }

    glm::mat4 PhysicsManager::getInterpolatedModelMatrix(const JPH::BodyID id) const {
        const auto& bodyInterface = m_physicsSystem->GetBodyInterface();
        JPH::RVec3 position;
        JPH::Quat rotation;
        bodyInterface.GetPositionAndRotation(id, position, rotation);

        const auto it = m_prevStates.find(id.GetIndexAndSequenceNumber());
        if (!bodyInterface.IsActive(id) || it == m_prevStates.end()) {
            return getModelMatrix(id);
        }

        const float alpha = getInterpolationAlpha();
        const glm::vec3 pos = glm::mix(it->second.position, PhysicsUtil::JPHToGLMVec3(position), alpha);
        const glm::quat rot = glm::slerp(it->second.rotation, glm::quat(rotation.GetW(), rotation.GetX(), rotation.GetY(), rotation.GetZ()), alpha);

        return glm::translate(glm::mat4(1.0f), pos) * glm::mat4_cast(rot);
    }

    void PhysicsManager::init() {
        JPH::RegisterDefaultAllocator();

        JPH::Trace = TraceImpl;
        JPH_IF_ENABLE_ASSERTS(JPH::AssertFailed = AssertFailedImpl);

        JPH::Factory::sInstance = new JPH::Factory();

        JPH::RegisterTypes();

        m_tempAllocator = std::make_unique<JPH::TempAllocatorImpl>(32 * 1024 * 1024);
        int threadCount = static_cast<int>(std::max(1u, std::thread::hardware_concurrency() / 2 - 1)); // hwCount / 2 - 1, since we need threads for our threadpool also
        m_jobSystemThreadPool = std::make_unique<JPH::JobSystemThreadPool>(JPH::cMaxPhysicsJobs, JPH::cMaxPhysicsBarriers, threadCount);
        m_broadPhaseLayer = std::make_unique<BroadPhaseLayer>();
        m_objectVsBroadPhaseLayerFilter = std::make_unique<ObjectLayerVsBroadPhaseLayerFilter>();
        m_objectLayerPairFilter = std::make_unique<ObjectLayerPairFilter>();

        m_physicsSystem = std::make_unique<JPH::PhysicsSystem>();
        m_physicsSystem->Init(MAX_BODIES, NUM_BODY_MUTEXES, MAX_BODY_PAIRS, MAX_CONTACT_CONSTRAINS, *m_broadPhaseLayer, *m_objectVsBroadPhaseLayerFilter, *m_objectLayerPairFilter);

        m_bodyActivationListener = std::make_unique<BodyActivationListener>();
        m_physicsSystem->SetBodyActivationListener(m_bodyActivationListener.get());

        m_contactListener = std::make_unique<ContactListener>();
        m_physicsSystem->SetContactListener(m_contactListener.get());
    }

    void PhysicsManager::update() {
        if (Engine::getEngine()->isFirstFrame()) {
            m_physicsSystem->OptimizeBroadPhase();
        }

        double frameDelta = Time::getDeltaTime();
        frameDelta = std::min(frameDelta, MAX_ACCOMULATED_TIME);
        m_accomulator += frameDelta;

        while (m_accomulator >= FIXED_DELTA_TIME) {
            PreUpdateEvent preUpdateEvent(FIXED_DELTA_TIME);
            EventManager::triggerEvent(preUpdateEvent);

            capturePreviousStates();

            m_physicsSystem->Update(FIXED_DELTA_TIME, COLLISION_STEPS, m_tempAllocator.get(), m_jobSystemThreadPool.get());

            PostUpdateEvent postUpdateEvent(FIXED_DELTA_TIME);
            EventManager::triggerEvent(postUpdateEvent);

            m_accomulator = m_accomulator - FIXED_DELTA_TIME;
        }
    }

    void PhysicsManager::exit() {
        JPH::UnregisterTypes();

        delete JPH::Factory::sInstance;
        JPH::Factory::sInstance = nullptr;
    }

    void PhysicsManager::TraceImpl(const char* inFMT, ...) {
        va_list list;
        va_start(list, inFMT);
        char buffer[1024];
        vsnprintf(buffer, sizeof(buffer), inFMT, list);
        va_end(list);

        // Print to the TTY
        KITA_ENGINE_DEBUG("[PhysicsManager] {}", buffer);
    }

    bool PhysicsManager::AssertFailedImpl(const char* inExpression, const char* inMessage, const char* inFile, JPH::uint inLine) {
        KITA_ENGINE_ERROR("{} : {} : ({}) {}", inFile, inLine, inExpression, (inMessage != nullptr ? inMessage : ""));

        return true;
    }

    JPH::ShapeSettings::ShapeResult PhysicsManager::createMeshShapeSettings(const Mesh& mesh) {
        if (mesh.getIndexBuffer() == nullptr) {
            JPH::TriangleList triangleList;

            auto& bufferData = mesh.getVertexBuffer().getBufferData();
            KITA_ENGINE_ASSERT(!bufferData.getVertices().empty(), "Mesh has no vertices");

            triangleList.reserve(bufferData.getVertexCount() / 3);

            KITA_ENGINE_ASSERT(bufferData.getVertexCount() % 3 == 0, "Vertices must be triangulated");

            for (size_t i = 0; i < bufferData.getVertexCount(); i = i + 3) {
                triangleList.push_back(JPH::Triangle(
                    PhysicsUtil::GLMToJPHFloat3(bufferData.getAttribute<glm::vec3>(i + 0, 0)),
                    PhysicsUtil::GLMToJPHFloat3(bufferData.getAttribute<glm::vec3>(i + 1, 0)),
                    PhysicsUtil::GLMToJPHFloat3(bufferData.getAttribute<glm::vec3>(i + 2, 0))));
            }

            return JPH::MeshShapeSettings(triangleList).Create();
        }

        JPH::VertexList vertexList;
        JPH::IndexedTriangleList triangleList;

        auto& bufferData = mesh.getVertexBuffer().getBufferData();
        KITA_ENGINE_ASSERT(!bufferData.getVertices().empty(), "Mesh has no vertices");

        vertexList.reserve(bufferData.getVertexCount());

        for (size_t i = 0; i < bufferData.getVertexCount(); ++i) {
            vertexList.push_back(PhysicsUtil::GLMToJPHFloat3(bufferData.getAttribute<glm::vec3>(i, 0)));
        }

        auto& indices = mesh.getIndexBuffer()->getIndices();
        triangleList.reserve(indices.size() / 3);

        KITA_ENGINE_ASSERT(indices.size() % 3 == 0, "Indices must be triangulated");

        for (size_t i = 0; i < indices.size(); i = i + 3) {
            triangleList.push_back(JPH::IndexedTriangle(indices[i + 0], indices[i + 1], indices[i + 2]));
        }

        return JPH::MeshShapeSettings(vertexList, triangleList).Create();
    }

    JPH::ShapeSettings::ShapeResult PhysicsManager::createConvexHullShape(const Mesh& mesh) {
        JPH::Array<JPH::Vec3> points;
        auto& bufferData = mesh.getVertexBuffer().getBufferData();
        points.reserve(bufferData.getVertexCount());
        for (size_t i = 0; i < bufferData.getVertexCount(); ++i) {
            points.emplace_back(PhysicsUtil::GLMToJPHVec3(bufferData.getAttribute<glm::vec3>(i, 0)));
        }

        return JPH::ConvexHullShapeSettings(points).Create();
    }

    JPH::Shape::ShapeResult PhysicsManager::createCompoundShape(Entity rootEntity, const glm::mat4& rootWorldMatrix, JPH::EMotionType motionType) {
        JPH::StaticCompoundShapeSettings compoundSettings;

        const glm::mat4 invRoot = glm::inverse(rootWorldMatrix);

        for (const auto& [mesh, worldTransform] : MeshUtil::getAllMeshInstancesFromEntity(rootEntity)) {
            JPH::Shape::ShapeResult result;

            if (motionType == JPH::EMotionType::Static) {
                result = createMeshShapeSettings(*mesh);
            } else if (motionType == JPH::EMotionType::Dynamic) {
                result = createConvexHullShape(*mesh);
            }

            const glm::mat4 relativeTransform = invRoot * worldTransform;
            const auto [position, rotation, scale] = TransformationUtil::decompose(relativeTransform);

            JPH::ShapeRefC subShape = result.Get();

            constexpr float kScaleEpsilon = 1e-4f;
            if (glm::any(glm::greaterThan(glm::abs(scale - glm::vec3(1.0f)), glm::vec3(kScaleEpsilon)))) {
                JPH::ScaledShapeSettings scaledSettings(subShape, JPH::Vec3(scale.x, scale.y, scale.z));
                auto scaledResult = scaledSettings.Create();
                if (scaledResult.HasError()) {
                    KITA_ENGINE_ERROR("[PhysicsManager] Failed to scale sub-shape: {}", scaledResult.GetError());
                    continue;
                }
                subShape = scaledResult.Get();
            }

            compoundSettings.AddShape(PhysicsUtil::GLMToJPHVec3(position), PhysicsUtil::GLMToJPHQuat(rotation), subShape);
        }

        return compoundSettings.Create();
    }

    void PhysicsManager::capturePreviousStates() {
        const auto& bodyInterface = m_physicsSystem->GetBodyInterface();

        JPH::BodyIDVector active;
        m_physicsSystem->GetActiveBodies(JPH::EBodyType::RigidBody, active);
        for (const JPH::BodyID id : active) {
            JPH::RVec3 position;
            JPH::Quat rotation;
            bodyInterface.GetPositionAndRotation(id, position, rotation);
            m_prevStates[id.GetIndexAndSequenceNumber()] = BodyState{.position = PhysicsUtil::JPHToGLMVec3(position), .rotation = glm::quat(rotation.GetW(), rotation.GetX(), rotation.GetY(), rotation.GetZ())};
        }
    }
} // Kita
