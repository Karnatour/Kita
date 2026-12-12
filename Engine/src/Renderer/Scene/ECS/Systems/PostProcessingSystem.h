#pragma once
#include "../../../../Core/DllTemplate.h"
#include "System.h"
#include "../../../../Assets/AssetManager.h"

namespace Kita {
    class KITAENGINE_API PostProcessingSystem : public System {
    public:
        explicit PostProcessingSystem(Scene& scene)
            : System(scene) {
        }

        int getOrder() override;
        void update() override;
        void render() override;

    private:
        AssetManager::AssetID m_shaderAssetID = AssetManager::INVALID_ASSET_ID;
    };
} // Kita
