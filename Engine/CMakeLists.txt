cmake_minimum_required(VERSION 4.2)
project(KitaEngine)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#Create DLL
add_library(KitaEngine SHARED
        src/Core/Logger.cpp
        src/Core/Logger.h
        src/Core/DllTemplate.h
        src/Core/Engine.cpp
        src/Core/Engine.h
        include/KitaEngine/Kita.h
        src/Core/DllMain.cpp
        src/Instances/IGameInstance.h
        src/Window/Window.cpp
        src/Window/Window.h
        src/Events/EventManager.h
        src/Events/Event.h
        src/Events/WindowEvents.cpp
        src/Events/WindowEvents.h
        src/Events/MouseEvents.cpp
        src/Events/MouseEvents.h
        src/Events/KeyboardEvents.cpp
        src/Events/KeyboardEvents.h
        src/Input/InputKeys.cpp
        src/Input/InputKeys.h
        src/Events/EventManager.cpp
        src/Input/Input.cpp
        src/Input/Input.h
        src/Window/Callbacks/WindowCallbacks.cpp
        src/Window/Callbacks/WindowCallbacks.h
        src/Window/Callbacks/KeyboardCallbacks.cpp
        src/Window/Callbacks/KeyboardCallbacks.h
        src/Window/Callbacks/MouseCallbacks.cpp
        src/Window/Callbacks/MouseCallbacks.h
        src/Renderer/Buffers/VertexBuffer.cpp
        src/Renderer/Buffers/VertexBuffer.h
        src/Renderer/Buffers/VertexArray.cpp
        src/Renderer/Buffers/VertexArray.h
        src/Renderer/Buffers/IndexBuffer.cpp
        src/Renderer/Buffers/IndexBuffer.h
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLVertexBuffer.cpp
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLVertexBuffer.h
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLIndexBuffer.cpp
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLIndexBuffer.h
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLVertexArray.cpp
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLVertexArray.h
        src/Renderer/Renderer.cpp
        src/Renderer/Renderer.h
        src/Assets/Mesh.cpp
        src/Assets/Mesh.h
        src/Renderer/Scene/Scene.cpp
        src/Renderer/Scene/Scene.h
        src/Renderer/Types/RenderingAPI.h
        src/Assets/Shader.cpp
        src/Assets/Shader.h
        src/Renderer/GraphicsAPI/OpenGL/GLShaders/GLShader.cpp
        src/Renderer/GraphicsAPI/OpenGL/GLShaders/GLShader.h
        src/File/FileReader.cpp
        src/File/FileReader.h
        src/Renderer/RendererAPI.h
        src/Renderer/RendererAPI.cpp
        src/Renderer/GraphicsAPI/OpenGL/GLRendererAPI.cpp
        src/Renderer/GraphicsAPI/OpenGL/GLRendererAPI.h
        src/Assets/Texture.cpp
        src/Assets/Texture.h
        src/Renderer/GraphicsAPI/OpenGL/GLTextures/GLTexture.cpp
        src/Renderer/GraphicsAPI/OpenGL/GLTextures/GLTexture.h
        vendor/stb_image/stb_image_init.cpp
        src/Renderer/Util/CameraUtil.cpp
        src/Renderer/Util/CameraUtil.h
        src/Core/Time.cpp
        src/Core/Time.h
        src/Renderer/Buffers/UniformBuffer.cpp
        src/Renderer/Buffers/UniformBuffer.h
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLUniformBuffer.cpp
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLUniformBuffer.h
        src/Renderer/Util/GeometryUtil.h
        src/Assets/KAsset.cpp
        src/Assets/KAsset.h
        src/Assets/AssetImporter.cpp
        src/Assets/AssetImporter.h
        src/Renderer/Util/GeometryUtil.cpp
        src/Renderer/Scene/ECS/Entity.cpp
        src/Renderer/Scene/ECS/Entity.h
        src/Renderer/Util/LightUtil.cpp
        src/Renderer/Util/LightUtil.h
        src/Renderer/Buffers/ShaderStorageBuffer.cpp
        src/Renderer/Buffers/ShaderStorageBuffer.h
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLShaderStorageBuffer.cpp
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLShaderStorageBuffer.h
        src/Renderer/Buffers/FrameBuffer.cpp
        src/Renderer/Buffers/FrameBuffer.h
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLFrameBuffer.cpp
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLFrameBuffer.h
        src/Renderer/Buffers/RenderBuffer.cpp
        src/Renderer/Buffers/RenderBuffer.h
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLRenderBuffer.cpp
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLRenderBuffer.h
        src/Renderer/Types/RendererTypes.h
        src/Core/Assert.h
        src/Renderer/Scene/ECS/Components/Components.h
        src/Renderer/Scene/ECS/Components/TransformationComponent.h
        src/Renderer/Scene/ECS/Components/MaterialComponent.h
        src/Renderer/Scene/ECS/Components/RelationshipComponents.h
        src/Renderer/Scene/ECS/Components/LightShadowComponents.h
        src/Renderer/Scene/ECS/Components/MeshComponent.h
        src/Renderer/Scene/ECS/Components/RenderTags.h
        src/Renderer/Scene/ECS/Components/UpdateTags.h
        src/Renderer/Util/TransformationUtil.cpp
        src/Renderer/Util/TransformationUtil.h
        src/Assets/Asset.h
        src/Assets/AssetManager.cpp
        src/Assets/AssetManager.h
        src/Renderer/Scene/ECS/Components/CameraComponent.h
        src/Renderer/Scene/ECS/Systems/CameraSystem.cpp
        src/Renderer/Scene/ECS/Systems/CameraSystem.h
        src/Renderer/Properties/CameraProperties.h
        src/Renderer/Scene/ECS/Systems/System.h
        src/Util/StringUtil.cpp
        src/Util/StringUtil.h
        src/Renderer/Scene/ECS/Systems/LightShadowSystem.cpp
        src/Renderer/Scene/ECS/Systems/LightShadowSystem.h
        src/Renderer/Properties/LightShadowProperties.h
        src/Renderer/Scene/ECS/Systems/GeometrySystem.cpp
        src/Renderer/Scene/ECS/Systems/GeometrySystem.h
        src/Renderer/Scene/ECS/Systems/SkyboxSystem.cpp
        src/Renderer/Scene/ECS/Systems/SkyboxSystem.h
        src/Renderer/Scene/ECS/Components/SkyboxComponent.h
        src/Renderer/Util/CubemapUtil.cpp
        src/Renderer/Util/CubemapUtil.h
        src/Renderer/Scene/ECS/Components/PathComponent.h
        src/Renderer/Scene/ECS/Systems/PostProcessingSystem.cpp
        src/Renderer/Scene/ECS/Systems/PostProcessingSystem.h
        src/Renderer/Scene/ECS/Components/PostProcessingComponent.h
        src/Renderer/Properties/PostProcessingProperties.h
        src/Renderer/Scene/ECS/Components/SceneSettingsComponent.h
        src/Renderer/Properties/SceneProperties.h
        src/Renderer/Scene/ECS/Components/NameComponent.h
        src/Core/Profiler.h
        src/Util/StringHash.h
        src/Physics/PhysicsManager.cpp
        src/Physics/PhysicsManager.h
        src/Physics/ObjectLayerPairFilter.cpp
        src/Physics/ObjectLayerPairFilter.h
        src/Physics/BroadPhaseLayer.cpp
        src/Physics/BroadPhaseLayer.h
        src/Physics/ObjectLayerVsBroadPhaseLayerFilter.cpp
        src/Physics/ObjectLayerVsBroadPhaseLayerFilter.h
        src/Physics/ContactListener.cpp
        src/Physics/ContactListener.h
        src/Physics/BodyActivationListener.cpp
        src/Physics/BodyActivationListener.h
        src/Physics/PhysicsLayers.h
        src/Renderer/Scene/ECS/Components/PhysicsComponent.h
        src/Physics/PhysicsBroadPhaseLayers.h
        src/Renderer/Util/MeshUtil.cpp
        src/Renderer/Util/MeshUtil.h
        src/Renderer/Scene/ECS/Systems/PhysicsSystem.cpp
        src/Renderer/Scene/ECS/Systems/PhysicsSystem.h
        src/Renderer/Scene/ECS/Components/PlayerCharacterComponent.h
        src/Renderer/Properties/PlayerCharacterProperties.h
        src/Renderer/Util/PhysicsUtil.cpp
        src/Renderer/Util/PhysicsUtil.h
        src/Renderer/Scene/ECS/EntityBuilder.cpp
        src/Renderer/Scene/ECS/EntityBuilder.h
        src/Events/PhysicsManagerEvents.cpp
        src/Events/PhysicsManagerEvents.h
        src/Renderer/Scene/ECS/Components/VehicleComponent.h
        src/Renderer/Properties/VehicleProperties.h
        src/Renderer/Util/PlayerUtil.cpp
        src/Renderer/Util/PlayerUtil.h
        src/World/Generation/Noise.cpp
        src/World/Generation/Noise.h
        src/World/Generation/WorldGenerator.cpp
        src/World/Generation/WorldGenerator.h
        src/World/Chunk.cpp
        src/World/Chunk.h
        src/World/ChunkPos.cpp
        src/World/ChunkPos.h
        src/Renderer/Scene/ECS/Systems/TerrainSystem.cpp
        src/Renderer/Scene/ECS/Systems/TerrainSystem.h
        src/Threading/ThreadPool.cpp
        src/Threading/ThreadPool.h
        src/Threading/Task.cpp
        src/Threading/Task.h
        src/World/Generation/ChunkData.h
        src/World/Generation/ChunkData.cpp
        src/Physics/PlayerContactListener.cpp
        src/Physics/PlayerContactListener.h
        src/Renderer/Buffers/DrawCommandBuffer.cpp
        src/Renderer/Buffers/DrawCommandBuffer.h
        src/Renderer/Properties/DrawCommandProperties.h
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLDrawCommandBuffer.cpp
        src/Renderer/GraphicsAPI/OpenGL/GLBuffers/GLDrawCommandBuffer.h
        src/World/Render/ChunkRenderPool.cpp
        src/World/Render/ChunkRenderPool.h
        src/Renderer/Scene/ECS/Systems/EnvironmentSystem.cpp
        src/Renderer/Scene/ECS/Systems/EnvironmentSystem.h
        src/Renderer/Scene/ECS/Components/EnvironmentComponent.h
        src/Renderer/Properties/EnvironmentProperties.h
        src/Renderer/DebugScope.h
        src/Renderer/GraphicsAPI/OpenGL/GLDebugScope.h
        src/Renderer/DebugScope.cpp
        src/Events/RendererEvents.cpp
        src/Events/RendererEvents.h
        src/Util/ColorUtil.cpp
        src/Util/ColorUtil.h
        src/Renderer/Vertex/VertexLayout.cpp
        src/Renderer/Vertex/VertexLayout.h
        src/Renderer/Vertex/VertexBufferData.cpp
        src/Renderer/Vertex/VertexBufferData.h
        src/Renderer/Vertex/VertexAttribute.cpp
        src/Renderer/Vertex/VertexAttribute.h
        src/Assets/AssetKey.cpp
        src/Assets/AssetKey.h
        src/World/Render/QuadTree.cpp
        src/World/Render/QuadTree.h
        src/World/Render/QuadNode.cpp
        src/World/Render/QuadNode.h
        src/World/Render/QuadNodeAABB.cpp
        src/World/Render/QuadNodeAABB.h
        src/Core/Hash.cpp
        src/Core/Hash.h
        src/World/Render/NodeKey.h
        src/Renderer/Frustum/Frustum.cpp
        src/Renderer/Frustum/Frustum.h
        src/Renderer/Frustum/AABB.cpp
        src/Renderer/Frustum/AABB.h
)

#Multithreaded compilation
target_compile_options(KitaEngine PRIVATE
        /MP
        /W4
        /permissive-
        /external:anglebrackets /external:W0
        /utf-8
)

find_package(spdlog CONFIG REQUIRED)
target_link_libraries(KitaEngine PUBLIC spdlog::spdlog)

find_package(glfw3 CONFIG REQUIRED)
target_link_libraries(KitaEngine PUBLIC glfw)
target_compile_definitions(KitaEngine PUBLIC GLFW_INCLUDE_NONE)

find_package(glad CONFIG REQUIRED)
target_link_libraries(KitaEngine PUBLIC glad::glad)

find_package(glm CONFIG REQUIRED)
target_link_libraries(KitaEngine PUBLIC glm::glm)
target_compile_definitions(KitaEngine PUBLIC GLM_FORCE_DEPTH_ZERO_TO_ONE GLM_ENABLE_EXPERIMENTAL)

find_package(Stb REQUIRED)

find_package(assimp CONFIG REQUIRED)
target_link_libraries(KitaEngine PUBLIC assimp::assimp)

find_package(magic_enum CONFIG REQUIRED)
target_link_libraries(KitaEngine PUBLIC magic_enum::magic_enum)

find_package(EnTT CONFIG REQUIRED)
target_link_libraries(KitaEngine PUBLIC EnTT::EnTT)

target_link_libraries(KitaEngine PUBLIC dwmapi)

find_package(xxHash CONFIG REQUIRED)
target_link_libraries(KitaEngine PUBLIC xxHash::xxhash)

find_package(Tracy CONFIG REQUIRED)
target_link_libraries(KitaEngine PUBLIC Tracy::TracyClient)
#Tracy vcpkg automatically defines TRACY_ENABLE so we must define KITA_TRACY_ENABLE if we want to enable it
#target_compile_definitions(KitaEngine PUBLIC KITA_TRACY_ENABLE)

find_package(Jolt CONFIG REQUIRED)
target_link_libraries(KitaEngine PUBLIC Jolt::Jolt)

set(FASTNOISE2_NOISETOOL OFF CACHE BOOL "Build Noise Tool" FORCE)
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../deps/FastNoise2" "${CMAKE_CURRENT_BINARY_DIR}/FastNoise2")
target_link_libraries(KitaEngine PUBLIC FastNoise)

#Workaround for vcpkg bug https://github.com/microsoft/vcpkg/issues/52343
add_custom_command(TARGET KitaEngine POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:Tracy::TracyClient>
        $<TARGET_FILE_DIR:KitaEngine>
)

get_property(_targets DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY IMPORTED_TARGETS)
message(STATUS "Imported targets: ${_targets}")

get_target_property(_defs Tracy::TracyClient INTERFACE_COMPILE_DEFINITIONS)
message(STATUS "Tracy interface defines: ${_defs}")
target_include_directories(KitaEngine PUBLIC ${PROJECT_SOURCE_DIR}/include)

target_precompile_headers(KitaEngine PRIVATE ${PROJECT_SOURCE_DIR}/src/kitapch.h)

#Add compile definitions for DLL
target_compile_definitions(KitaEngine PRIVATE KITAENGINE_EXPORTS $<$<CONFIG:Debug>:KITA_BUILD_DEBUG>
)