#include "Renderer.h"
#include "../Assets/Shader.h"
#include "../Core/Engine.h"
#include "../Assets/Mesh.h"
#include "../Events/EventManager.h"
#include "../Events/RendererEvents.h"
#include "Buffers/FrameBuffer.h"

namespace Kita {
    Renderer::Renderer(const RenderingAPI api) {
        m_api = api;
        m_rendererAPI = RendererAPI::createPtr(api);
        m_rendererAPI->init();

        EventManager::listenToEvent<FrameBufferResized>([this](const FrameBufferResized& event) { onFrameBufferResize(event); });

        setClipControl(ClipControlOrigin::LOWER_LEFT, ClipControlDepth::ZERO_TO_ONE);

        enableCapability(Capability::DEPTH_TEST);
        setDepthFunc(DepthFunction::GREATER);
        setDepthClear(0.0f);

        enableCapability(Capability::CULL_FACE);
        setCullMode(CullMode::BACK);

        m_mainFramebuffer = FrameBuffer::createPtr(m_viewport, {{.bufT = BufferType::COLOR, .attT = FrameBuffer::AttachType::TEXTURE}, {.bufT = BufferType::DEPTH, .attT = FrameBuffer::AttachType::TEXTURE}}, true, 1);

        m_outputFramebuffer = FrameBuffer::createPtr(m_viewport, {{.bufT = BufferType::COLOR, .attT = FrameBuffer::AttachType::TEXTURE}}, true, 1);
    }

    RenderingAPI Renderer::getAPI() {
        return m_api;
    }

    std::pair<int, int> Renderer::getViewport() const {
        return m_viewport;
    }

    void Renderer::setViewport(const std::pair<int, int> resolution, const bool rewriteStoredPair) {
        if (rewriteStoredPair) {
            m_viewport = resolution;
        }
        m_rendererAPI->setViewport(resolution);
    }

    void Renderer::restoreViewport() {
        m_rendererAPI->setViewport(m_viewport);
    }

    void Renderer::renderMesh(const Mesh& mesh, Shader& shader, const glm::mat4& modelMatrix, const std::span<Texture* const> textures, const bool skipSetMaterial) {
        KITA_ENGINE_PROFILE("Render mesh");

        shader.bind();

        if (!skipSetMaterial) {
            setMaterialInShader(shader, textures);
        }
        shader.setUniformMat4("model", modelMatrix);

        mesh.getVertexArray().bind();
        if (mesh.getIndexBuffer()) {
            m_rendererAPI->drawElements(DrawMode::TRIANGLES, mesh.getIndexBuffer()->getIndices().size());
        } else {
            m_rendererAPI->drawArrays(DrawMode::TRIANGLES, mesh.getVertexBuffer().getBufferData().getVertices().size());
        }
    }

    void Renderer::drawTerrain(const Mesh& mesh, const std::unique_ptr<DrawCommandBuffer>& drawCommandBuffer, const size_t count) {
        KITA_ENGINE_PROFILE("Render terrain");

        mesh.getVertexArray().bind();
        const size_t offset = drawCommandBuffer->bind();

        switch (drawCommandBuffer->getType()) {
            case DrawCommandBuffer::Type::ARRAYS:
                m_rendererAPI->multiDrawArraysIndirect(DrawMode::TRIANGLES, offset, count);
                break;
            case DrawCommandBuffer::Type::ELEMENTS:
                m_rendererAPI->multiDrawElementsIndirect(DrawMode::TRIANGLES, offset, count);
                break;
        }
    }

    void Renderer::setMaterialInShader(Shader& shader, const std::span<Texture* const> textures) {
        KITA_ENGINE_PROFILE("Set material in shader");

        resetTextureState(shader);
        setTexturesInShader(shader, textures);
        shader.setUniformUnsignedInt("textureState", static_cast<uint32_t>(m_textureFlags));
    }

    void Renderer::resetTextureState(Shader& shader) {
        m_textureFlags = Texture::TextureFlags::NONE;
        shader.setUniformUnsignedInt("textureState", static_cast<uint32_t>(m_textureFlags));
    }

    void Renderer::clearColor(const float red, const float green, const float blue, const float alpha) {
        m_rendererAPI->clearColor(red, green, blue, alpha);
    }

    void Renderer::clearBit(const std::span<const ClearBit> bits) {
        m_rendererAPI->clearBit(bits);
    }

    void Renderer::enableCapability(const Capability capability) {
        m_rendererAPI->enableCapability(capability);
    }

    void Renderer::disableCapability(const Capability capability) {
        m_rendererAPI->disableCapability(capability);
    }

    void Renderer::enableBufferWrite(const BufferType bufferType) {
        m_rendererAPI->enableBufferWrite(bufferType);
    }

    void Renderer::disableBufferWrite(const BufferType bufferType) {
        m_rendererAPI->disableBufferWrite(bufferType);
    }

    void Renderer::setDepthFunc(const DepthFunction function) {
        m_rendererAPI->setDepthFunc(function);
    }

    void Renderer::setCullMode(const CullMode mode) {
        m_rendererAPI->setCullMode(mode);
    }

    void Renderer::setBlendFunc(const BlendFunc functionSrc, const BlendFunc functionDst) {
        m_rendererAPI->setBlendFunc(functionSrc, functionDst);
    }

    void Renderer::setBlendFuncForTarget(const size_t target, const BlendFunc functionSrc, const BlendFunc functionDst) {
        m_rendererAPI->setBlendFuncForTarget(target, functionSrc, functionDst);
    }

    void Renderer::setDepthClear(const double value) {
        m_rendererAPI->setDepthClear(value);
    }

    void Renderer::setClipControl(const ClipControlOrigin origin, const ClipControlDepth depth) {
        m_rendererAPI->setClipControl(origin, depth);
    }

    bool Renderer::queryParameterBool(const Parameter parameter) const {
        return m_rendererAPI->queryParameterBool(parameter);
    }

    int Renderer::queryParameterInt(const Parameter parameter) const {
        return m_rendererAPI->queryParameterInt(parameter);
    }

    float Renderer::queryParameterFloat(const Parameter parameter) const {
        return m_rendererAPI->queryParameterFloat(parameter);
    }

    double Renderer::queryParameterDouble(const Parameter parameter) const {
        return m_rendererAPI->queryParameterDouble(parameter);
    }

    FrameBuffer& Renderer::getOutputFramebuffer() const {
        return *m_outputFramebuffer;
    }

    FrameBuffer& Renderer::getMainFramebuffer() const {
        return *m_mainFramebuffer;
    }

    void Renderer::setTexturesInShader(Shader& shader, const std::span<Texture* const> textures) {
        KITA_ENGINE_PROFILE("Set textures in shader");

        for (const auto texture : textures) {
            if (texture == nullptr) {
                continue;
            }
            switch (texture->getType()) {
                case Texture::TextureType::ALBEDO:
                    shader.setTextureUniform("albedoTex", 0);
                    texture->bind(0);
                    m_textureFlags |= Texture::TextureFlags::ALBEDO;
                    break;
                case Texture::TextureType::METALLIC_ROUGHNESS:
                    shader.setTextureUniform("metallicRoughnessTex", 1);
                    texture->bind(1);
                    m_textureFlags |= Texture::TextureFlags::METALLIC_ROUGHNESS;
                    break;
                case Texture::TextureType::CUBEMAP:
                    shader.setTextureUniform("cubemapTex", 2);
                    texture->bind(2);
                    m_textureFlags |= Texture::TextureFlags::CUBEMAP;
                    break;
                case Texture::TextureType::COLOR:
                    shader.setTextureUniform("colorTex", 3);
                    texture->bind(3);
                    m_textureFlags |= Texture::TextureFlags::COLOR;
                    break;
                case Texture::TextureType::DEPTH:
                    shader.setTextureUniform("depthTex", 4);
                    texture->bind(4);
                    m_textureFlags |= Texture::TextureFlags::DEPTH;
                    break;
                case Texture::TextureType::STENCIL:
                    shader.setTextureUniform("stencilTex", 5);
                    texture->bind(5);
                    m_textureFlags |= Texture::TextureFlags::STENCIL;
                    break;
                case Texture::TextureType::SKYBOX:
                    shader.setTextureUniform("skyboxTex", 6);
                    texture->bind(6);
                    m_textureFlags |= Texture::TextureFlags::SKYBOX;
                    break;
                case Texture::TextureType::NORMAL:
                    shader.setTextureUniform("normalTex", 7);
                    texture->bind(7);
                    m_textureFlags |= Texture::TextureFlags::NORMAL;
                    break;
                case Texture::TextureType::DEPTH_ARRAY:
                    shader.setTextureUniform("depthTexArray", 8);
                    texture->bind(8);
                    m_textureFlags |= Texture::TextureFlags::DEPTH_ARRAY;
                    break;
                case Texture::TextureType::DISPLACEMENT:
                    shader.setTextureUniform("displacementTex", 9);
                    texture->bind(9);
                    m_textureFlags |= Texture::TextureFlags::DISPLACEMENT;
                    break;
                case Texture::TextureType::AMBIENT_OCCLUSION:
                    shader.setTextureUniform("ambientOcclusionTex", 10);
                    texture->bind(10);
                    m_textureFlags |= Texture::TextureFlags::AMBIENT_OCCLUSION;
                    break;
                case Texture::TextureType::OPACITY:
                    shader.setTextureUniform("opacityTex", 11);
                    texture->bind(11);
                    m_textureFlags |= Texture::TextureFlags::OPACITY;
                    break;
                case Texture::TextureType::ACCUMULATION:
                    shader.setTextureUniform("accumTex", 12);
                    texture->bind(12);
                    m_textureFlags |= Texture::TextureFlags::ACCUMULATION;
                    break;
                case Texture::TextureType::REVEALAGE:
                    shader.setTextureUniform("revealTex", 13);
                    texture->bind(13);
                    m_textureFlags |= Texture::TextureFlags::REVEALAGE;
                    break;
                case Texture::TextureType::BRDF_LUT:
                    shader.setTextureUniform("brdfLutTex", 14);
                    texture->bind(14);
                    m_textureFlags |= Texture::TextureFlags::BRDF_LUT;
                    break;
                case Texture::TextureType::PREFILTER:
                    shader.setTextureUniform("prefilterTex", 15);
                    texture->bind(15);
                    m_textureFlags |= Texture::TextureFlags::PREFILTER;
                    break;
                default:
                    KITA_ENGINE_WARN("Texture: {}, type is NONE or Unknown, unable to bind into shader", texture->getPaths().front().string());
                    break;
            }
        }
        shader.markTextureUniformAsSet();
    }

    void Renderer::onFrameBufferResize(const FrameBufferResized& event) {
        m_mainFramebuffer->resize(event.getResolution());
        m_outputFramebuffer->resize(event.getResolution());
        setViewport(event.getResolution(), true);

        ViewportResized viewportResizedEvent = ViewportResized(event.getResolution());
        EventManager::triggerEvent(viewportResizedEvent);
    }
} // Kita
