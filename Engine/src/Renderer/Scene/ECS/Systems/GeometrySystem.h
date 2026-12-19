#pragma once
#include "../../../../Core/DllTemplate.h"
#include "System.h"
#include "../Entity.h"
#include "../../../../Assets/AssetManager.h"
#include "../Components/Components.h"
#include "../../../../Core/Engine.h"
#include "../../../../Events/RendererEvents.h"

namespace Kita {
    class KITAENGINE_API GeometrySystem : public System {
    public:
        explicit GeometrySystem(Scene& scene) :
            System(scene) {
        }

        int getOrder() override;
        void update() override;
        void render() override;

    private:
        void onViewportResized(const ViewportResized& event);

        template <typename RenderLayer>
            requires std::same_as<RenderLayer, RenderInOpaqueLayer> || std::same_as<RenderLayer, RenderInCutoutLayer> || std::same_as<RenderLayer, RenderInTransparentLayer>
        // ReSharper disable once CppMemberFunctionMayBeConst
        void renderLayer(const std::vector<entt::entity>& children, const glm::mat4& worldModel) {
            const auto& assetManager = Engine::getEngine()->getAssetManager();
            auto& renderer = Engine::getEngine()->getRenderer();

            for (const auto child : children) {
                if (Entity childEntity(&m_scene, child); childEntity.hasAllComponents<MeshComponent, MaterialComponent, RenderLayer>()) {
                    Mesh& mesh = assetManager.getAsset<Mesh>(childEntity.getComponent<MeshComponent>().meshID);

                    const auto& material = childEntity.getComponent<MaterialComponent>();
                    Shader& shader = assetManager.getAsset<Shader>(material.shaderID);

                    shader.bind();
                    shader.setUniformVec4("baseColorFactor", material.materialFactors.baseColorFactor);
                    shader.setUniformFloat("baseMetallicFactor", material.materialFactors.baseMetallicFactor);
                    shader.setUniformFloat("baseRoughnessFactor", material.materialFactors.baseRoughnessFactor);
                    shader.setUniformFloat("iblIntensity", m_scene.contextGet<SceneSettingsComponent>()->properties.iblIntensity); //TODO Move to UBO ?

                    renderer.renderMesh(mesh, shader, worldModel, fetchTextures(assetManager, material));
                }
            }
        }

        void renderOpaque();
        void renderCutout();
        void renderTransparent();
        void renderComposite();

        std::array<Texture*, 11> fetchTextures(const AssetManager& assetManager, const MaterialComponent& materialCmp) const;

        Texture* m_skyboxTexture = nullptr;
        Texture* m_directionalShadowTexture = nullptr;
        Texture* m_prefilterTexture = nullptr;
        Texture* m_brdfLookUpTableTexture = nullptr;

        std::unique_ptr<FrameBuffer> m_transparentFBO;
        AssetManager::AssetID m_compositeShaderAssetID = AssetManager::INVALID_ASSET_ID;
    };
} // Kita
