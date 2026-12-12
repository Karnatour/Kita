#pragma once

#include <optional>
#include <Jolt/Physics/EActivation.h>

#include "Entity.h"
#include "../../../Assets/AssetManager.h"
#include "../../../Core/DllTemplate.h"
#include "../../../Physics/PhysicsLayers.h"
#include "Components/TransformationComponent.h"

namespace Kita {
    class AssetManager;

    struct KITAENGINE_API EntityBuilder {
        static Entity createDirectionalLight(Scene& scene, bool castShadows = true);
        static Entity createPlayerCharacter(Scene& scene, const std::optional<std::string>& name, const glm::vec3& position = glm::vec3(0.0f));
        static Entity createVehicle(Scene& scene, const std::string& path, const glm::vec3& position = glm::vec3(0.0f), bool fourWheelDrive = false);
        static Entity createActiveCamera(Scene& scene);
        static Entity createRootRenderEntity(Scene& scene, const std::optional<std::string>& name, const std::optional<TransformationComponent>& transformationComponent = std::nullopt);
        static Entity createNodeRenderEntity(Scene& scene, const std::optional<std::string>& name, const std::optional<TransformationComponent>& transformationComponent = std::nullopt);
        static Entity createChildRenderEntity(Scene& scene, AssetManager::AssetID meshAssetID, AssetManager::AssetID shaderAssetID, AssetManager::AssetID albedoTextureAssetID);
        static bool finalizeStaticBody(Entity rootEntity, PhysicsLayers::Layers layer, JPH::EActivation activate);
    };
} // Kita
