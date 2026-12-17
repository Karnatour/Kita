#pragma once
#include "../../../../Core/DllTemplate.h"
#include "System.h"
#include "../../../../Assets/AssetManager.h"
#include "../../../Buffers/FrameBuffer.h"
#include "../Components/SkyboxComponent.h"

namespace Kita {
    class KITAENGINE_API SkyboxSystem : public System{
    public:
        static constexpr std::pair<int,int> CUBEMAP_FACE_RES = std::make_pair(2048,2048);
        static constexpr std::pair<int,int> IRRADIANCE_RES = std::make_pair(32,32);
        static constexpr std::pair<int,int> PREFILTER_RES = std::make_pair(128,128);
        static constexpr unsigned int PREFILTER_MIPMAP_LEVELS = 5;

        static constexpr std::pair<int,int> BRDF_LUT_RES = std::make_pair(512,512);

        explicit SkyboxSystem(Scene& scene)
            : System(scene) {
        }

        int getOrder() override;
        void update() override;
        void render() override;

    private:
        void convertSkyboxTextureToCubemap(SkyboxComponent& skyboxComponent);
        void convertCubemapToIrradiance(SkyboxComponent& skyboxComponent);
        void convertCubemapToPrefilter(SkyboxComponent& skyboxComponent);
        void createBRDFLookUpTableTexture(SkyboxComponent& skyboxComponent);
        void createAssetsIfNotExists();

        std::unique_ptr<FrameBuffer> m_cubemapCaptureFBO;
        AssetManager::AssetID m_skyboxTextureID = AssetManager::INVALID_ASSET_ID;

        AssetManager::AssetID m_skyboxBuilderShaderID = AssetManager::INVALID_ASSET_ID;
        AssetManager::AssetID m_skyboxBuilderIrradianceShaderID = AssetManager::INVALID_ASSET_ID;
        AssetManager::AssetID m_skyboxBuilderPrefilterShaderID = AssetManager::INVALID_ASSET_ID;

        AssetManager::AssetID m_skyboxRenderShaderID = AssetManager::INVALID_ASSET_ID;

        std::unique_ptr<FrameBuffer> m_BRDFLookUpTableFBO;
        AssetManager::AssetID m_BRDFLookUpTableShaderID = AssetManager::INVALID_ASSET_ID;
    };
} // Kita
