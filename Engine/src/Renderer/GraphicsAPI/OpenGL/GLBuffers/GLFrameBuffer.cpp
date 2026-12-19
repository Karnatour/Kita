#include "GLFrameBuffer.h"

#include <glm/gtc/type_ptr.hpp>
#include <magic_enum/magic_enum.hpp>

#include "../GLRendererAPI.h"
#include "../../../../Core/Engine.h"
#include "../../../../Window/Window.h"

namespace Kita {
    GLFrameBuffer::GLFrameBuffer(const std::optional<std::pair<int, int>>& resolution, const std::initializer_list<AttachInfo> attachments, const bool highPrecision, const int layers) :
        FrameBuffer(resolution, attachments, highPrecision, layers) {
        glCreateFramebuffers(1, &m_fbo);

        createAndAttachAttachments();

        if (!attachments.empty() && m_colorTextures.empty() && m_colorRenderBuffer == nullptr) {
            glNamedFramebufferDrawBuffer(m_fbo, GL_NONE);
            glNamedFramebufferReadBuffer(m_fbo, GL_NONE);
        }

        verifyBuild();
    }

    GLFrameBuffer::~GLFrameBuffer() {
        if (m_fbo != 0) {
            glDeleteFramebuffers(1, &m_fbo);
            m_fbo = 0;
        }
    }

    void GLFrameBuffer::bind() {
        glBindFramebuffer(GL_FRAMEBUFFER, m_fbo);
    }

    void GLFrameBuffer::unbind() {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void GLFrameBuffer::attachCubemapFace(const Texture& cubemapTexture, const int faceIndex, const unsigned int mipmapLevel) {
        m_resolution = cubemapTexture.getResolution();
        glNamedFramebufferTextureLayer(m_fbo, GL_COLOR_ATTACHMENT0, cubemapTexture.getTexture(), mipmapLevel, faceIndex);
    }

    void GLFrameBuffer::attachExternalTexture(const BufferType bufferType, const Texture& texture) {
        m_resolution = texture.getResolution();
        switch (bufferType) {
            case BufferType::COLOR:
                glNamedFramebufferTexture(m_fbo, GL_COLOR_ATTACHMENT0, texture.getTexture(), 0);
                break;
            case BufferType::DEPTH:
                glNamedFramebufferTexture(m_fbo, GL_DEPTH_STENCIL_ATTACHMENT, texture.getTexture(), 0);
                break;
            default:
                KITA_ENGINE_ERROR("Trying to attach unsupported buffertype texture {}", magic_enum::enum_name(bufferType));
                break;
        }
        verifyBuild();
    }

    void GLFrameBuffer::resize(const std::pair<int, int>& newResolution) {
        m_resolution = newResolution;
        destroyAttachments();
        createAndAttachAttachments();

        verifyBuild();
    }

    void GLFrameBuffer::clear(const BufferType type, const size_t target, const glm::vec4& value) {
        glClearNamedFramebufferfv(m_fbo, GLRendererAPI::convertBufferTypeToGL(type), static_cast<GLint>(target), glm::value_ptr(value));
    }

    void GLFrameBuffer::createAndAttachAttachments() {
        for (const auto& [bufferType, attachmentType, textureFormat,textureType, textureWrap, textureFilter] : m_attachments) {
            switch (attachmentType) {
                case AttachType::RENDERBUFFER:
                    createAndAttachRenderBuffer(bufferType);
                    break;
                case AttachType::TEXTURE:
                    createAndAttachTexture(bufferType, m_highPrecision, textureFormat, textureType, textureWrap, textureFilter);
                    break;
            }
        }

        if (m_colorTextures.size() > 1) {
            std::vector<GLenum> drawBuffers;
            for (size_t i = 0; i < m_colorTextures.size(); ++i) {
                drawBuffers.push_back(GL_COLOR_ATTACHMENT0 + static_cast<GLenum>(i));
            }
            glNamedFramebufferDrawBuffers(m_fbo, static_cast<GLsizei>(m_colorTextures.size()), drawBuffers.data());
        }
    }

    void GLFrameBuffer::createAndAttachRenderBuffer(const BufferType bufferType) {
        KITA_ENGINE_INFO("Creating RBO at {}x{}", m_resolution.first, m_resolution.second);
        switch (bufferType) {
            case BufferType::COLOR:
                m_colorRenderBuffer = RenderBuffer::createPtr(m_resolution, bufferType);
                glNamedFramebufferRenderbuffer(m_fbo, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, m_colorRenderBuffer->getRBO());
                break;
            case BufferType::DEPTH:
                m_depthRenderBuffer = RenderBuffer::createPtr(m_resolution, bufferType);
                glNamedFramebufferRenderbuffer(m_fbo, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_depthRenderBuffer->getRBO());
                break;
            default:
                KITA_ENGINE_ERROR("Trying to create and attach unsupported buffertype framebuffer renderbuffer {}", magic_enum::enum_name(bufferType));
                break;
        }
    }

    void GLFrameBuffer::createAndAttachTexture(const BufferType bufferType, const bool highPrecision, const std::optional<Texture::TextureFormat> format, const std::optional<Texture::TextureType> textureType,
                                               const std::optional<Texture::TextureWrap> textureWrap, const std::optional<Texture::TextureFilter> textureFilter) {
        switch (bufferType) {
            case BufferType::COLOR: {
                auto& colorTexture = m_colorTextures.emplace_back(Texture::createPtr());
                m_layers > 1
                    ? colorTexture->createBufferTypeTextureArray(m_resolution, bufferType, highPrecision, m_layers, format)
                    : colorTexture->createBufferTypeTexture(m_resolution, bufferType, highPrecision, format, textureType, textureWrap, textureFilter);
                glNamedFramebufferTexture(m_fbo, GL_COLOR_ATTACHMENT0 + static_cast<GLenum>(m_colorTextures.size() - 1), colorTexture->getTexture(), 0);
                break;
            }
            case BufferType::DEPTH:
                m_depthTexture = Texture::createPtr();
                m_layers > 1
                    ? m_depthTexture->createBufferTypeTextureArray(m_resolution, bufferType, highPrecision, m_layers, format)
                    : m_depthTexture->createBufferTypeTexture(m_resolution, bufferType, highPrecision, format, textureType, textureWrap, textureFilter);
                glNamedFramebufferTexture(m_fbo, GL_DEPTH_STENCIL_ATTACHMENT, m_depthTexture->getTexture(), 0);
                break;
            default:
                KITA_ENGINE_ERROR("Trying to create and attach unsupported buffertype framebuffer texture {}", magic_enum::enum_name(bufferType));
                break;
        }
    }

    void GLFrameBuffer::destroyAttachments() {
        for (const auto& texture : m_colorTextures) {
            texture->destroy();
        }
        m_colorTextures.clear();

        if (m_depthTexture) {
            m_depthTexture->destroy();
            m_depthTexture.reset();
        }
        if (m_colorRenderBuffer) {
            m_colorRenderBuffer->destroy();
            m_colorRenderBuffer.reset();
        }
        if (m_depthRenderBuffer) {
            m_depthRenderBuffer->destroy();
            m_depthRenderBuffer.reset();
        }
    }

    void GLFrameBuffer::verifyBuild() {
        if (m_attachments.empty()) {
            KITA_ENGINE_WARN("Framebuffer has no attachments, skipping build check");
            return;
        }

        if (glCheckNamedFramebufferStatus(m_fbo, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            KITA_ENGINE_ERROR("Framebuffer build error {}", m_fbo);
        }
    }
} // Kita
