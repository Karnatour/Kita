#pragma once
#include "../../../../Assets/AssetManager.h"

namespace Kita {
    struct MaterialComponent {
        enum class MaterialType : uint32_t {
            // Mark as uint32_t for KAsset
            OPAQUE = 1,
            CUTOUT = 2,
            TRANSPARENT = 3
        };

        struct MaterialFactors {
            glm::vec4 baseColorFactor = glm::vec4(1.0f);
            float baseMetallicFactor = 0.0f;
            float baseRoughnessFactor = 1.0f;
        };

        AssetManager::AssetID shaderID = AssetManager::DEFAULT_ASSET_ID;

        AssetManager::AssetID albedoTextureID = AssetManager::INVALID_ASSET_ID;
        AssetManager::AssetID metallicRoughnessTextureID = AssetManager::INVALID_ASSET_ID;
        AssetManager::AssetID normalTextureID = AssetManager::INVALID_ASSET_ID;
        AssetManager::AssetID displacementTextureID = AssetManager::INVALID_ASSET_ID;
        AssetManager::AssetID ambientOcclusionTextureID = AssetManager::INVALID_ASSET_ID;
        AssetManager::AssetID opacityTextureID = AssetManager::INVALID_ASSET_ID;
        MaterialFactors materialFactors;

        MaterialType type = MaterialType::OPAQUE;
    };
} //Kita
