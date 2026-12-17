#include "AssetImporter.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <assimp/GltfMaterial.h>

#include "KAsset.h"
#include "../Core/Engine.h"
#include "../Renderer/Scene/ECS/Components/Components.h"
#include "../Renderer/Scene/ECS/Components/RenderTags.h"
#include "../Renderer/Scene/ECS/Systems/SkyboxSystem.h"

namespace Kita {
    namespace {
        std::pair<MaterialComponent::MaterialType, MaterialComponent::MaterialFactors> getMaterialTypeFactors(const aiMaterial* aiMaterial) {
            aiColor4D baseColor(1.0f, 1.0f, 1.0f, 1.0f);
            if (aiMaterial->Get(AI_MATKEY_BASE_COLOR, baseColor) != AI_SUCCESS) {
                // non-glTF fallback
                aiMaterial->Get(AI_MATKEY_COLOR_DIFFUSE, baseColor);
                aiMaterial->Get(AI_MATKEY_OPACITY, baseColor.a);
            }

            float metallic = 0.0f;
            float roughness = 1.0f;
            aiMaterial->Get(AI_MATKEY_METALLIC_FACTOR, metallic);
            aiMaterial->Get(AI_MATKEY_ROUGHNESS_FACTOR, roughness);

            auto materialType = MaterialComponent::MaterialType::OPAQUE;
            if (aiString alphaMode; aiMaterial->Get(AI_MATKEY_GLTF_ALPHAMODE, alphaMode) == AI_SUCCESS) {
                const std::string mode = alphaMode.C_Str();
                if (mode == "BLEND") {
                    materialType = MaterialComponent::MaterialType::TRANSPARENT;
                } else if (mode == "MASK") {
                    materialType = MaterialComponent::MaterialType::CUTOUT;
                }
            } else if (baseColor.a < 1.0f) {
                // non-glTF formats: We don't support transparent so assume it's cutout
                materialType = MaterialComponent::MaterialType::CUTOUT;
            }

            MaterialComponent::MaterialFactors factors;
            factors.baseColorFactor = glm::vec4(baseColor.r, baseColor.g, baseColor.b, baseColor.a);
            factors.baseMetallicFactor = metallic;
            factors.baseRoughnessFactor = roughness;

            return std::make_pair(materialType, factors);
        }
    }

    std::expected<Entity, AssetImporter::ImportError> AssetImporter::importModel(const std::filesystem::path& path, Scene& scene, const bool skipPhysics) {
        /*std::expected<Entity, ImportError> result = KAsset::loadFromFile(path, scene, skipPhysics);
        if (result) {
            return result;
        }

        if (result.error() == ImportError::HASH_MISMATCH) {
            KITA_ENGINE_INFO("[AssetImporter] Hash mismatch for asset: {}", path.string());
        }*/

        const std::filesystem::path filePath(MODELS_PREFIX / path);
        KITA_ENGINE_INFO("[AssetImporter] Starting process of model: {}", filePath.string());


        if (!std::filesystem::exists(filePath)) {
            KITA_ENGINE_ERROR("[AssetImporter] File is not existing {}", filePath.string());
            return std::unexpected(ImportError::FILE);
        }

        Assimp::Importer importer;

        importer.SetPropertyInteger(AI_CONFIG_PP_SBP_REMOVE, aiPrimitiveType_POINT | aiPrimitiveType_LINE);

        constexpr int flags =
            aiProcess_Triangulate |
            aiProcess_SortByPType |
            aiProcess_FindDegenerates |
            aiProcess_FindInvalidData |
            aiProcess_GenSmoothNormals |
            aiProcess_GenUVCoords |
            aiProcess_CalcTangentSpace |
            aiProcess_JoinIdenticalVertices |
            aiProcess_ImproveCacheLocality |
            aiProcess_RemoveRedundantMaterials |
            aiProcess_GenBoundingBoxes |
            aiProcess_ValidateDataStructure;

        const aiScene* aiScene = importer.ReadFile(filePath.string(), static_cast<unsigned int>(flags));

        if (!aiScene || aiScene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !aiScene->mRootNode) {
            return std::unexpected(ImportError::FILE);
        }

        auto rootEntity = scene.createEntity();

        const auto materials = importMaterials(aiScene, path);

        processNode(aiScene, aiScene->mRootNode, scene, rootEntity, materials, aiMatrix4x4(), path);

        if (!skipPhysics) {
            rootEntity.addComponent<PhysicsComponent>(PhysicsComponent{.bodyID = Engine::getEngine()->getPhysicsManager().createBody(rootEntity, JPH::EMotionType::Static, PhysicsLayers::STATIC, JPH::EActivation::Activate)});
        }

        //KAsset::saveToFile(rootEntity, path);
        rootEntity.addComponent<PathComponent>(path);

        return rootEntity;
    }

    std::vector<MaterialComponent> AssetImporter::importMaterials(const aiScene* aiScene, const std::filesystem::path& path) {
        std::vector<MaterialComponent> materials;
        materials.resize(aiScene->mNumMaterials);

        for (unsigned int materialIndex = 0; materialIndex < aiScene->mNumMaterials; ++materialIndex) {
            const aiMaterial* aiMaterial = aiScene->mMaterials[materialIndex];
            KITA_ENGINE_INFO("[AssetImporter] Starting import of material: {}", aiMaterial->GetName().C_Str());
            auto& [shaderID, albedoTexID, metallicRoughnessTexID, normalTexID, displacementTexID, ambientOcclusionTexID, opacityTexID, materialFactors, materialType] = materials[materialIndex];

            auto [newMaterialType, newMaterialFactors] = getMaterialTypeFactors(aiMaterial);
            materialType = newMaterialType;
            materialFactors = newMaterialFactors;
            if (newMaterialType == MaterialComponent::MaterialType::TRANSPARENT) {
                shaderID = Engine::getEngine()->getAssetManager().getOrCreateAsset<Shader>(
                    AssetKey{"KitaDefaultVertex.glsl", "KitaDefaultFragmentTransparent.glsl"}, {},
                    std::vector{Shader::vert(),
                                Shader::frag({Shader::define("MAX_CASCADES", std::to_string(DirectionalShadowProperties::MAX_CASCADES)), Shader::define("MAX_REFLECTION_LOD", std::to_string(SkyboxSystem::PREFILTER_MIPMAP_LEVELS - 1))})}).id;
            }

            if (auto albedoTexture = importTexture(aiTextureType_BASE_COLOR, *aiMaterial, path).or_else([&]() { return importTexture(aiTextureType_DIFFUSE, *aiMaterial, path); })) {
                albedoTexID = albedoTexture.value();
            }
            if (auto metallicRoughnessTexture = importTexture(aiTextureType_GLTF_METALLIC_ROUGHNESS, *aiMaterial, path)) {
                metallicRoughnessTexID = metallicRoughnessTexture.value();
            }
            if (auto normalTexture = importTexture(aiTextureType_NORMAL_CAMERA, *aiMaterial, path).or_else([&]() { return importTexture(aiTextureType_NORMALS, *aiMaterial, path); })) {
                normalTexID = normalTexture.value();
            }
            if (auto displacementTexture = importTexture(aiTextureType_DISPLACEMENT, *aiMaterial, path)) {
                displacementTexID = displacementTexture.value();
            }
            if (auto ambientOcclusionTexture = importTexture(aiTextureType_AMBIENT_OCCLUSION, *aiMaterial, path)) {
                ambientOcclusionTexID = ambientOcclusionTexture.value();
            }
            if (auto opacityTexture = importTexture(aiTextureType_OPACITY, *aiMaterial, path)) {
                opacityTexID = opacityTexture.value();
                //Last fallback if CUTOUT object returns opacity of 1.0f;
                if (newMaterialType != MaterialComponent::MaterialType::TRANSPARENT) {
                    materialType = MaterialComponent::MaterialType::CUTOUT;
                }
            }
        }

        return materials;
    }

    void AssetImporter::processNode(const aiScene* aiScene, const aiNode* aiNode, Scene& scene, Entity parentEntity, const std::vector<MaterialComponent>& materials, const aiMatrix4x4& parentTransform, const std::filesystem::path& path) {
        if (aiNode == nullptr || (aiNode->mNumMeshes == 0 && aiNode->mChildren == nullptr)) {
            return;
        }

        const aiMatrix4x4 worldTransform = parentTransform * aiNode->mTransformation;

        KITA_ENGINE_DEBUG("[AssetImporter] Starting process of node: {}", aiNode->mName.C_Str());

        parentEntity.addComponent<ChildrenComponent>();
        parentEntity.addComponent<NameComponent>(NameComponent{.name = aiNode->mName.C_Str()});
        parentEntity.addComponent<TransformationComponent>(TransformationComponent{.localModel = convertAiModelMatrixToGLM(aiNode->mTransformation), .worldModel = convertAiModelMatrixToGLM(worldTransform)});
        parentEntity.addComponent<RenderInShadowPass>();
        parentEntity.addComponent<RenderInMainPass>();

        // we must fetch the component before every addition since entt can reallocate and invalidate the reference
        for (unsigned int m = 0; m < aiNode->mNumMeshes; m++) {
            const aiMesh* aiMesh = aiScene->mMeshes[aiNode->mMeshes[m]];
            parentEntity.getComponent<ChildrenComponent>().children.emplace_back(processMesh(aiMesh, m, scene, materials, path));
        }

        for (unsigned int i = 0; i < aiNode->mNumChildren; i++) {
            const Entity newNodeEntity = scene.createEntity();
            parentEntity.getComponent<ChildrenComponent>().children.emplace_back(newNodeEntity);
            processNode(aiScene, aiNode->mChildren[i], scene, newNodeEntity, materials, worldTransform, path);
        }
    }

    Entity AssetImporter::processMesh(const aiMesh* aiMesh, const unsigned int meshIndex, Scene& scene, const std::vector<MaterialComponent>& materials, const std::filesystem::path& path) {
        KITA_ENGINE_DEBUG("[AssetImporter] Starting process of mesh: {}", aiMesh->mName.C_Str());

        Entity newEntity = scene.createEntity();

        std::vector<std::byte> vertices;
        std::vector<unsigned int> indices;

        vertices.reserve(aiMesh->mNumVertices * vertexSize);
        for (unsigned int v = 0; v < aiMesh->mNumVertices; v++) {
            vertices.append_range(importVertex(*aiMesh, v));
        }

        for (unsigned int f = 0; f < aiMesh->mNumFaces; f++) {
            const aiFace& aiFace = aiMesh->mFaces[f];
            indices.insert(indices.end(), aiFace.mIndices, aiFace.mIndices + aiFace.mNumIndices);
        }

        addMaterialComponent(newEntity, aiMesh, materials);
        addRenderLayer(newEntity, aiMesh, materials);

        auto& assetManager = Engine::getEngine()->getAssetManager();
        const auto meshID = assetManager.getOrCreateAsset<Mesh>(AssetKey{path.string() + aiMesh->mName.C_Str() + std::to_string(meshIndex)}, {}, VertexBufferData(std::move(vertices), VertexLayout::getDefaultVertexLayout()),
                                                                std::move(indices)).id;

        newEntity.addComponent<MeshComponent>(MeshComponent{.meshID = meshID});
        newEntity.addComponent<NameComponent>(NameComponent{.name = aiMesh->mName.C_Str()});
        return newEntity;
    }

    void AssetImporter::addMaterialComponent(Entity entity, const aiMesh* aiMesh, const std::vector<MaterialComponent>& materials) {
        if (aiMesh->mMaterialIndex >= materials.size()) {
            KITA_ENGINE_ERROR("[AssetImporter] Invalid material index for mesh: {}", aiMesh->mName.C_Str());
            entity.addComponent<MaterialComponent>();
            return;
        }

        entity.addComponent<MaterialComponent>(materials[aiMesh->mMaterialIndex]);
    }

    void AssetImporter::addRenderLayer(Entity entity, const aiMesh* aiMesh, const std::vector<MaterialComponent>& materials) {
        if (aiMesh->mMaterialIndex >= materials.size()) {
            KITA_ENGINE_ERROR("[AssetImporter] Invalid material index for mesh adding Opaque layer by default for: {}", aiMesh->mName.C_Str());
            entity.addComponent<RenderInOpaqueLayer>();
            return;
        }

        const auto materialType = materials[aiMesh->mMaterialIndex].type;
        if (materialType == MaterialComponent::MaterialType::OPAQUE) {
            entity.addComponent<RenderInOpaqueLayer>();
        } else if (materialType == MaterialComponent::MaterialType::CUTOUT) {
            entity.addComponent<RenderInCutoutLayer>();
        } else if (materialType == MaterialComponent::MaterialType::TRANSPARENT) {
            entity.addComponent<RenderInTransparentLayer>();
        }
    }

    glm::mat4 AssetImporter::convertAiModelMatrixToGLM(const aiMatrix4x4& aiMatrix) {
        return {
            aiMatrix.a1, aiMatrix.b1, aiMatrix.c1, aiMatrix.d1,
            aiMatrix.a2, aiMatrix.b2, aiMatrix.c2, aiMatrix.d2,
            aiMatrix.a3, aiMatrix.b3, aiMatrix.c3, aiMatrix.d3,
            aiMatrix.a4, aiMatrix.b4, aiMatrix.c4, aiMatrix.d4
        };
    }

    std::vector<std::byte> AssetImporter::importVertex(const aiMesh& aiMesh, const unsigned int index) {
        std::vector<std::byte> vertex;

        // Position
        VertexBufferData::appendBytes(vertex, aiMesh.mVertices[index]);

        if (aiMesh.HasVertexColors(0)) {
            VertexBufferData::appendBytes(vertex, aiMesh.mColors[0][index]);
        } else {
            VertexBufferData::appendBytes(vertex, glm::vec4(1.0f));
        }

        if (aiMesh.HasTextureCoords(0)) {
            const aiVector3D& uv = aiMesh.mTextureCoords[0][index];
            VertexBufferData::appendBytes(vertex, glm::vec2(uv.x, uv.y));
        } else {
            VertexBufferData::appendBytes(vertex, glm::vec2(0.0f, 0.0f));
        }

        if (aiMesh.HasNormals()) {
            VertexBufferData::appendBytes(vertex, aiMesh.mNormals[index]);
        } else {
            VertexBufferData::appendBytes(vertex, glm::vec3(0.0f, 1.0f, 0.0f));
        }

        if (aiMesh.HasTangentsAndBitangents()) {
            VertexBufferData::appendBytes(vertex, aiMesh.mTangents[index]);
            VertexBufferData::appendBytes(vertex, aiMesh.mBitangents[index]);
        } else {
            VertexBufferData::appendBytes(vertex, glm::vec3(1.0f, 0.0f, 0.0f));
            VertexBufferData::appendBytes(vertex, glm::vec3(0.0f, 0.0f, 1.0f));
        }

        KITA_ENGINE_ASSERT(vertex.size() == vertexSize, "[AssetImporter] Vertex size doesn't match expected layout");
        return vertex;
    }

    Texture::TextureType AssetImporter::assimpToKitaTextureType(const aiTextureType& ai_texture) {
        switch (ai_texture) {
            case aiTextureType_BASE_COLOR:
            case aiTextureType_DIFFUSE:
                return Texture::TextureType::ALBEDO;
            case aiTextureType_GLTF_METALLIC_ROUGHNESS:
                return Texture::TextureType::METALLIC_ROUGHNESS;
            case aiTextureType_DISPLACEMENT:
                return Texture::TextureType::DISPLACEMENT;
            case aiTextureType_AMBIENT_OCCLUSION:
                return Texture::TextureType::AMBIENT_OCCLUSION;
            case aiTextureType_OPACITY:
                return Texture::TextureType::OPACITY;
            case aiTextureType_NORMAL_CAMERA:
            case aiTextureType_NORMALS:
                return Texture::TextureType::NORMAL;
            default:
                KITA_ENGINE_WARN("[AssetImporter] Tried to convert not supported texture type: {}", magic_enum::enum_name(ai_texture));
                return Texture::TextureType::NONE;
        }
    }

    std::optional<AssetManager::AssetID> AssetImporter::importTexture(const aiTextureType textureType, const aiMaterial& aiMaterial, const std::filesystem::path& path) {
        if (aiMaterial.GetTextureCount(textureType) == 0) {
            KITA_ENGINE_WARN("[AssetImporter] Material {} has no textures for this texture type {}", aiMaterial.GetName().C_Str(), magic_enum::enum_name(textureType));
            return std::nullopt;
        }

        if (aiMaterial.GetTextureCount(textureType) > 1) {
            KITA_ENGINE_WARN("[AssetImporter] Material {} has more than one texture for texture type {}", aiMaterial.GetName().C_Str(), magic_enum::enum_name(textureType));
        }

        aiString aiStr;
        aiMaterial.GetTexture(textureType, 0, &aiStr);

        std::filesystem::path texturePath = path;
        texturePath.replace_filename(aiStr.C_Str());

        //Move texture to AssetManager texture folder
        moveTexture(texturePath);

        return Engine::getEngine()->getAssetManager().getOrCreateAsset<Texture>(AssetKey{texturePath}, {}, assimpToKitaTextureType(textureType), std::nullopt).id;
    }

    void AssetImporter::moveTexture(const std::filesystem::path& texturePath) {
        if (std::filesystem::exists(MODELS_PREFIX / texturePath)) {
            std::filesystem::create_directories(AssetManager::TEXTURE_PREFIX / texturePath.parent_path());
            std::filesystem::rename(MODELS_PREFIX / texturePath, AssetManager::TEXTURE_PREFIX / texturePath);
        }
    }
} // Kita
