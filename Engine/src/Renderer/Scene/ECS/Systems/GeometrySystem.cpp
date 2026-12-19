#include "GeometrySystem.h"

#include "../../Scene.h"
#include "../../../DebugScope.h"
#include "../../../../Core/Engine.h"
#include "../../../../Events/EventManager.h"
#include "../Components/Components.h"

namespace Kita {
    int GeometrySystem::getOrder() {
        return Order::GEOMETRY;
    }

    void GeometrySystem::update() {
        if (Engine::getEngine()->isFirstFrame()) {
            EventManager::listenToEvent<ViewportResized>([this](const ViewportResized& event) { onViewportResized(event); });
        }
    }

    void GeometrySystem::render() {
        KITA_ENGINE_PROFILE("Geometry system render");
        const auto debugScope = DebugScope::createPtr();
        debugScope->scope("Geometry pass");

        // ReSharper disable once CppLocalVariableMayBeConst
        auto& renderer = Engine::getEngine()->getRenderer();
        renderer.getMainFramebuffer().bind();

        m_skyboxTexture = &Engine::getEngine()->getAssetManager().getAsset<Texture>(m_scene.contextGet<SkyboxComponent>()->skyboxID);
        m_prefilterTexture = &Engine::getEngine()->getAssetManager().getAsset<Texture>(m_scene.contextGet<SkyboxComponent>()->prefilterCubemapID);
        m_brdfLookUpTableTexture = &Engine::getEngine()->getAssetManager().getAsset<Texture>(m_scene.contextGet<SkyboxComponent>()->brdfLookUpTableID);
        if (const auto* directionalShadowComponent = m_scene.contextGet<DirectionalShadowComponent>()) {
            m_directionalShadowTexture = directionalShadowComponent->properties.texture;
        }

        renderOpaque();
        renderCutout();
        renderTransparent();
        renderComposite();

        renderer.getMainFramebuffer().unbind();
    }

    void GeometrySystem::onViewportResized(const ViewportResized& event) {
        if (m_transparentFBO != nullptr) {
            m_transparentFBO->resize(event.getResolution());
            m_transparentFBO->attachExternalTexture(BufferType::DEPTH, *Engine::getEngine()->getRenderer().getMainFramebuffer().getDepthTexture());
        }
    }

    void GeometrySystem::renderOpaque() {
        const auto debugScope = DebugScope::createPtr();
        debugScope->scope("Geometry opaque pass");

        for (const auto& [entity, childrenComponent, transformationComponent] : m_scene.view<ChildrenComponent, TransformationComponent, RenderInMainPass>().each()) {
            renderLayer<RenderInOpaqueLayer>(childrenComponent.children, transformationComponent.worldModel);
        }
    }

    void GeometrySystem::renderCutout() {
        const auto debugScope = DebugScope::createPtr();
        debugScope->scope("Geometry cutout pass");

        auto& renderer = Engine::getEngine()->getRenderer();

        renderer.disableCapability(Capability::CULL_FACE);
        for (const auto& [entity, childrenComponent, transformationComponent] : m_scene.view<ChildrenComponent, TransformationComponent, RenderInMainPass>().each()) {
            renderLayer<RenderInCutoutLayer>(childrenComponent.children, transformationComponent.worldModel);
        }
        renderer.enableCapability(Capability::CULL_FACE);
    }

    void GeometrySystem::renderTransparent() {
        const auto debugScope = DebugScope::createPtr();
        debugScope->scope("Geometry transparent pass");

        auto& renderer = Engine::getEngine()->getRenderer();

        if (m_transparentFBO == nullptr) {
            m_transparentFBO = FrameBuffer::createPtr(
                renderer.getViewport(),
                {
                    FrameBuffer::AttachInfo{.bufT = BufferType::COLOR, .attT = FrameBuffer::AttachType::TEXTURE, .format = Texture::TextureFormat::RGBA16F, .type = Texture::TextureType::ACCUMULATION},
                    FrameBuffer::AttachInfo{.bufT = BufferType::COLOR, .attT = FrameBuffer::AttachType::TEXTURE, .format = Texture::TextureFormat::R8, .type = Texture::TextureType::REVEALAGE}
                });
            m_transparentFBO->attachExternalTexture(BufferType::DEPTH, *renderer.getMainFramebuffer().getDepthTexture());
        }

        renderer.disableBufferWrite(BufferType::DEPTH);
        renderer.enableCapability(Capability::BLEND);
        renderer.setBlendFuncForTarget(0, BlendFunc::ONE, BlendFunc::ONE);
        renderer.setBlendFuncForTarget(1, BlendFunc::ZERO, BlendFunc::ONE_MINUS_SRC_COLOR);

        m_transparentFBO->bind();
        m_transparentFBO->clear(BufferType::COLOR, 0, glm::vec4(0.0f)); // accumulation buffer
        m_transparentFBO->clear(BufferType::COLOR, 1, glm::vec4(1.0f)); // revealage buffer

        for (const auto& [entity, childrenComponent, transformationComponent] : m_scene.view<ChildrenComponent, TransformationComponent, RenderInMainPass>().each()) {
            renderLayer<RenderInTransparentLayer>(childrenComponent.children, transformationComponent.worldModel);
        }

        renderer.getMainFramebuffer().bind();
        renderer.disableCapability(Capability::BLEND);
        renderer.enableBufferWrite(BufferType::DEPTH);
    }

    void GeometrySystem::renderComposite() {
        const auto debugScope = DebugScope::createPtr();
        debugScope->scope("Geometry composite pass");

        auto& renderer = Engine::getEngine()->getRenderer();
        auto& assetManager = Engine::getEngine()->getAssetManager();

        renderer.disableBufferWrite(BufferType::DEPTH);
        renderer.setDepthFunc(DepthFunction::ALWAYS);
        renderer.enableCapability(Capability::BLEND);
        renderer.setBlendFunc(BlendFunc::SRC_ALPHA, BlendFunc::ONE_MINUS_SRC_ALPHA);
        renderer.getMainFramebuffer().bind();

        if (m_compositeShaderAssetID == AssetManager::INVALID_ASSET_ID) {
            m_compositeShaderAssetID = assetManager.getOrCreateAsset<Shader>(AssetKey{"KitaCompositeVertex.glsl", "KitaCompositeFragment.glsl"}, {}, std::vector{Shader::vert(), Shader::frag()}).id;
        }

        renderer.renderMesh(assetManager.getAsset<Mesh>(AssetKey{Geometry::getQuadKey()}), assetManager.getAsset<Shader>(m_compositeShaderAssetID), glm::mat4(1.0f), {{m_transparentFBO->getColorTexture(0), m_transparentFBO->getColorTexture(1)}});

        renderer.disableCapability(Capability::BLEND);
        renderer.setDepthFunc(DepthFunction::GREATER);
        renderer.enableBufferWrite(BufferType::DEPTH);
    }

    std::array<Texture*, 11> GeometrySystem::fetchTextures(const AssetManager& assetManager, const MaterialComponent& materialCmp) const {
        KITA_ENGINE_PROFILE("Texture fetch");
        std::array<Texture*, 11> textures = {};

        if (materialCmp.albedoTextureID != AssetManager::INVALID_ASSET_ID) {
            textures[0] = &assetManager.getAsset<Texture>(materialCmp.albedoTextureID);
        }

        if (materialCmp.metallicRoughnessTextureID != AssetManager::INVALID_ASSET_ID) {
            textures[1] = &assetManager.getAsset<Texture>(materialCmp.metallicRoughnessTextureID);
        }

        if (materialCmp.normalTextureID != AssetManager::INVALID_ASSET_ID) {
            textures[3] = &assetManager.getAsset<Texture>(materialCmp.normalTextureID);
        }

        if (materialCmp.displacementTextureID != AssetManager::INVALID_ASSET_ID) {
            textures[4] = &assetManager.getAsset<Texture>(materialCmp.displacementTextureID);
        }

        if (materialCmp.ambientOcclusionTextureID != AssetManager::INVALID_ASSET_ID) {
            textures[5] = &assetManager.getAsset<Texture>(materialCmp.ambientOcclusionTextureID);
        }

        if (materialCmp.opacityTextureID != AssetManager::INVALID_ASSET_ID) {
            textures[6] = &assetManager.getAsset<Texture>(materialCmp.opacityTextureID);
        }

        textures[7] = m_skyboxTexture;

        textures[8] = m_directionalShadowTexture;

        textures[9] = m_prefilterTexture;

        textures[10] = m_brdfLookUpTableTexture;

        return textures;
    }
} // Kita
