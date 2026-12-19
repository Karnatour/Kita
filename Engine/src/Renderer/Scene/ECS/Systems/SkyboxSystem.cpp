#include "SkyboxSystem.h"

#include "../../../DebugScope.h"
#include "../../../../Core/Engine.h"
#include "../../../Util/CubemapUtil.h"
#include "../Components/SkyboxComponent.h"

namespace Kita {
    int SkyboxSystem::getOrder() {
        return Order::SKYBOX;
    }

    void SkyboxSystem::update() {
    }

    void SkyboxSystem::render() {
        KITA_ENGINE_PROFILE("Skybox system render");
        const auto debugScope = DebugScope::createPtr();
        debugScope->scope("Skybox pass");

        auto skyboxComponent = m_scene.contextGet<SkyboxComponent>();
        if (!skyboxComponent) {
            return;
        }

        auto& renderer = Engine::getEngine()->getRenderer();
        auto& assetManager = Engine::getEngine()->getAssetManager();

        createAssetsIfNotExists();

        renderer.disableCapability(Capability::CULL_FACE);

        if (m_cubemapCaptureFBO == nullptr) {
            //temp attachments so FBO is complete
            m_cubemapCaptureFBO = m_cubemapCaptureFBO->createPtr(
                std::make_pair(1, 1),
                {{.bufT = BufferType::COLOR, .attT = FrameBuffer::AttachType::TEXTURE}, {.bufT = BufferType::DEPTH, .attT = FrameBuffer::AttachType::RENDERBUFFER}},
                true, 1);
            convertSkyboxTextureToCubemap(*skyboxComponent); //TODO Release skybox texture
            convertCubemapToIrradiance(*skyboxComponent);
            convertCubemapToPrefilter(*skyboxComponent);
        }

        if (m_BRDFLookUpTableFBO == nullptr) {
            m_BRDFLookUpTableFBO = m_BRDFLookUpTableFBO->createPtr(std::nullopt, {});
            createBRDFLookUpTableTexture(*skyboxComponent);
        }

        if (m_skyboxTextureID != skyboxComponent->skyboxID) {
            convertSkyboxTextureToCubemap(*skyboxComponent);
            convertCubemapToIrradiance(*skyboxComponent);
            convertCubemapToPrefilter(*skyboxComponent);
        }

        renderer.getMainFramebuffer().bind();
        renderer.setDepthFunc(DepthFunction::GEQUAL);
        renderer.disableBufferWrite(BufferType::DEPTH);

        renderer.renderMesh(assetManager.getAsset<Mesh>(AssetKey{Geometry::getCubeKey()}), assetManager.getAsset<Shader>(m_skyboxRenderShaderID), glm::mat4(1.0f), {{&assetManager.getAsset<Texture>(skyboxComponent->cubemapID)}});

        renderer.enableBufferWrite(BufferType::DEPTH);
        renderer.setDepthFunc(DepthFunction::GREATER);
        renderer.getMainFramebuffer().unbind();

        renderer.enableCapability(Capability::CULL_FACE);
    }

    void SkyboxSystem::convertSkyboxTextureToCubemap(SkyboxComponent& skyboxComponent) {
        const auto debugScope = DebugScope::createPtr();
        debugScope->scope("Skybox texture to cubemap");

        auto& renderer = Engine::getEngine()->getRenderer();
        auto& assetManager = Engine::getEngine()->getAssetManager();

        m_skyboxTextureID = skyboxComponent.skyboxID;

        m_cubemapCaptureFBO->resize(CUBEMAP_FACE_RES);
        renderer.setViewport(CUBEMAP_FACE_RES, false);
        m_cubemapCaptureFBO->bind();

        if (skyboxComponent.cubemapID == AssetManager::INVALID_ASSET_ID) {
            skyboxComponent.cubemapID = assetManager.getOrCreateAsset<Texture>(AssetKey{"Kita::SkyboxSystem::Cubemap"}, {}, Texture::TextureType::CUBEMAP, CUBEMAP_FACE_RES).id;
        }

        auto& cubemapTexture = assetManager.getAsset<Texture>(skyboxComponent.cubemapID);
        auto& skyboxTexture = assetManager.getAsset<Texture>(skyboxComponent.skyboxID);
        auto& builderShader = assetManager.getAsset<Shader>(m_skyboxBuilderShaderID);

        builderShader.bind();
        builderShader.setUniformMat4("projection", CubemapUtil::getCubemapCaptureProjection());

        const std::vector<glm::mat4> captureViews = CubemapUtil::getCubemapCaptureViews();
        for (int i = 0; i < 6; ++i) {
            m_cubemapCaptureFBO->attachCubemapFace(cubemapTexture, i, 0);

            builderShader.setUniformMat4("view", captureViews[i]);

            renderer.clearBit({{ClearBit::COLOR, ClearBit::DEPTH}});
            renderer.renderMesh(assetManager.getAsset<Mesh>(AssetKey{Geometry::getCubeKey()}), builderShader, glm::mat4(1.0f), {{&skyboxTexture}});
        }
        cubemapTexture.generateMipmaps();
        m_cubemapCaptureFBO->unbind();
        renderer.restoreViewport();
    }

    void SkyboxSystem::convertCubemapToIrradiance(SkyboxComponent& skyboxComponent) {
        const auto debugScope = DebugScope::createPtr();
        debugScope->scope("Cubemap to irradiance");

        auto& renderer = Engine::getEngine()->getRenderer();
        auto& assetManager = Engine::getEngine()->getAssetManager();

        m_cubemapCaptureFBO->resize(IRRADIANCE_RES);
        renderer.setViewport(IRRADIANCE_RES, false);
        m_cubemapCaptureFBO->bind();

        if (skyboxComponent.irradianceCubemapID == AssetManager::INVALID_ASSET_ID) {
            skyboxComponent.irradianceCubemapID = assetManager.getOrCreateAsset<Texture>(AssetKey{"Kita::SkyboxSystem::IrradianceCubemap"}, {}, Texture::TextureType::CUBEMAP, IRRADIANCE_RES).id;
        }

        auto& inputCubemapTexture = assetManager.getAsset<Texture>(skyboxComponent.cubemapID);
        const auto& irradianceCubemapTexture = assetManager.getAsset<Texture>(skyboxComponent.irradianceCubemapID);
        auto& convertShader = assetManager.getAsset<Shader>(m_skyboxBuilderIrradianceShaderID);

        convertShader.bind();
        convertShader.setUniformMat4("projection", CubemapUtil::getCubemapCaptureProjection());

        const std::vector<glm::mat4> captureViews = CubemapUtil::getCubemapCaptureViews();
        for (int i = 0; i < 6; ++i) {
            m_cubemapCaptureFBO->attachCubemapFace(irradianceCubemapTexture, i, 0);

            convertShader.setUniformMat4("view", captureViews[i]);

            renderer.clearBit({{ClearBit::COLOR, ClearBit::DEPTH}});
            renderer.renderMesh(assetManager.getAsset<Mesh>(AssetKey{Geometry::getCubeKey()}), convertShader, glm::mat4(1.0f), {{&inputCubemapTexture}});
        }

        m_cubemapCaptureFBO->unbind();
        renderer.restoreViewport();
    }

    void SkyboxSystem::convertCubemapToPrefilter(SkyboxComponent& skyboxComponent) {
        const auto debugScope = DebugScope::createPtr();
        debugScope->scope("Cubemap to prefilter");

        auto& renderer = Engine::getEngine()->getRenderer();
        auto& assetManager = Engine::getEngine()->getAssetManager();

        if (skyboxComponent.prefilterCubemapID == AssetManager::INVALID_ASSET_ID) {
            skyboxComponent.prefilterCubemapID = assetManager.getOrCreateAsset<Texture>(AssetKey{"Kita::SkyboxSystem::PrefilterCubemap"}, {}, Texture::TextureType::PREFILTER, PREFILTER_RES).id;
        }

        auto& inputCubemapTexture = assetManager.getAsset<Texture>(skyboxComponent.cubemapID);
        auto& prefilterCubemapTexture = assetManager.getAsset<Texture>(skyboxComponent.prefilterCubemapID);
        prefilterCubemapTexture.generateMipmaps(0, PREFILTER_MIPMAP_LEVELS - 1);

        auto& prefilterShader = assetManager.getAsset<Shader>(m_skyboxBuilderPrefilterShaderID);
        prefilterShader.bind();
        prefilterShader.setUniformMat4("projection", CubemapUtil::getCubemapCaptureProjection());
        prefilterShader.setUniformFloat("cubemapResolution", static_cast<float>(CUBEMAP_FACE_RES.first));

        const std::vector<glm::mat4> captureViews = CubemapUtil::getCubemapCaptureViews();

        m_cubemapCaptureFBO->bind();
        for (unsigned int mipmapLevel = 0; mipmapLevel < PREFILTER_MIPMAP_LEVELS; ++mipmapLevel) {
            const auto newResolution = std::make_pair(PREFILTER_RES.first >> mipmapLevel, PREFILTER_RES.second >> mipmapLevel);

            m_cubemapCaptureFBO->resize(newResolution);
            renderer.setViewport(newResolution, false);

            const float roughness = static_cast<float>(mipmapLevel) / static_cast<float>(PREFILTER_MIPMAP_LEVELS - 1);
            prefilterShader.setUniformFloat("roughness", roughness);

            for (int i = 0; i < 6; ++i) {
                m_cubemapCaptureFBO->attachCubemapFace(prefilterCubemapTexture, i, mipmapLevel);

                prefilterShader.setUniformMat4("view", captureViews[i]);

                renderer.clearBit({{ClearBit::COLOR, ClearBit::DEPTH}});
                renderer.renderMesh(assetManager.getAsset<Mesh>(AssetKey{Geometry::getCubeKey()}), prefilterShader, glm::mat4(1.0f), {{&inputCubemapTexture}});
            }
        }

        m_cubemapCaptureFBO->unbind();
        renderer.restoreViewport();
    }

    void SkyboxSystem::createBRDFLookUpTableTexture(SkyboxComponent& skyboxComponent) {
        auto& renderer = Engine::getEngine()->getRenderer();
        auto& assetManager = Engine::getEngine()->getAssetManager();

        if (skyboxComponent.brdfLookUpTableID == AssetManager::INVALID_ASSET_ID) {
            skyboxComponent.brdfLookUpTableID = assetManager.getOrCreateAsset<Texture>(AssetKey{"Kita::SkyboxSystem::BRDFLookUpTable"}, {}, Texture::TextureType::BRDF_LUT, BRDF_LUT_RES,
                                                                                       Texture::TextureFormat::RG16F, Texture::TextureWrap::CLAMP_TO_EDGE, Texture::TextureFilter::LINEAR).id;
        }
        m_BRDFLookUpTableFBO->attachExternalTexture(BufferType::COLOR, assetManager.getAsset<Texture>(skyboxComponent.brdfLookUpTableID));

        m_BRDFLookUpTableFBO->bind();
        renderer.setViewport(BRDF_LUT_RES, false);
        renderer.clearBit({{ClearBit::COLOR, ClearBit::DEPTH}});
        renderer.renderMesh(assetManager.getAsset<Mesh>(AssetKey{Geometry::getQuadKey()}), assetManager.getAsset<Shader>(m_BRDFLookUpTableShaderID), glm::mat4(1.0f));

        m_BRDFLookUpTableFBO->unbind();
        renderer.restoreViewport();
    }

    void SkyboxSystem::createAssetsIfNotExists() {
        auto& assetManager = Engine::getEngine()->getAssetManager();

        if (m_skyboxBuilderShaderID == AssetManager::INVALID_ASSET_ID) {
            m_skyboxBuilderShaderID = assetManager.getOrCreateAsset<Shader>(AssetKey{"KitaSkyboxBuilderVertex.glsl", "KitaSkyboxBuilderFragment.glsl"}, {}, std::vector{Shader::vert(), Shader::frag()}).id;
        }
        if (m_skyboxBuilderIrradianceShaderID == AssetManager::INVALID_ASSET_ID) {
            m_skyboxBuilderIrradianceShaderID = assetManager.getOrCreateAsset<Shader>(AssetKey{"KitaSkyboxBuilderVertex.glsl", "KitaSkyboxBuilderIrradianceFragment.glsl"}, {}, std::vector{Shader::vert(), Shader::frag()}).id;
        }
        if (m_skyboxRenderShaderID == AssetManager::INVALID_ASSET_ID) {
            m_skyboxRenderShaderID = assetManager.getOrCreateAsset<Shader>(AssetKey{"KitaSkyboxRenderVertex.glsl", "KitaSkyboxRenderFragment.glsl"}, {}, std::vector{Shader::vert(), Shader::frag()}).id;
        }
        if (m_skyboxBuilderPrefilterShaderID == AssetManager::INVALID_ASSET_ID) {
            m_skyboxBuilderPrefilterShaderID = assetManager.getOrCreateAsset<Shader>(AssetKey{"KitaSkyboxBuilderVertex.glsl", "KitaSkyboxBuilderPrefilterFragment.glsl"}, {}, std::vector{Shader::vert(), Shader::frag()}).id;
        }

        if (m_BRDFLookUpTableShaderID == AssetManager::INVALID_ASSET_ID) {
            m_BRDFLookUpTableShaderID = assetManager.getOrCreateAsset<Shader>(AssetKey{"KitaFullscreenQuadVertex.glsl", "KitaSkyboxBRDFLookUpTable.glsl"}, {}, std::vector{Shader::vert(), Shader::frag()}).id;
        }
    }
} // Kita
