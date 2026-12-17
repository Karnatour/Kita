#pragma once
#include "../../../../Assets/AssetManager.h"

namespace Kita {
    // Only skyboxID must be provided, SkyboxSystem will create cubemapID, irradianceCubemapID and prefilterCubemapID
    struct SkyboxComponent {
        AssetManager::AssetID skyboxID = AssetManager::INVALID_ASSET_ID;
        AssetManager::AssetID cubemapID = AssetManager::INVALID_ASSET_ID;
        AssetManager::AssetID irradianceCubemapID = AssetManager::INVALID_ASSET_ID;
        AssetManager::AssetID prefilterCubemapID = AssetManager::INVALID_ASSET_ID;
        AssetManager::AssetID brdfLookUpTableID = AssetManager::INVALID_ASSET_ID;
    };
} // Kita
