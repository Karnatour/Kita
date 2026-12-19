#pragma once
#include "../../../Buffers/FrameBuffer.h"

namespace Kita {
    class GLFrameBuffer final : public FrameBuffer {
    public:
        GLFrameBuffer(const std::optional<std::pair<int, int>>& resolution, std::initializer_list<AttachInfo> attachments, bool highPrecision, int layers);
        ~GLFrameBuffer() override;
        void bind() override;
        void unbind() override;
        void attachCubemapFace(const Texture& cubemapTexture, int faceIndex, unsigned int mipmapLevel) override;
        void attachExternalTexture(BufferType bufferType, const Texture& texture) override;
        void resize(const std::pair<int, int>& newResolution) override;
        void clear(BufferType type, size_t target, const glm::vec4& value) override;

    private:
        void createAndAttachAttachments();
        void createAndAttachRenderBuffer(BufferType bufferType);
        void createAndAttachTexture(BufferType bufferType, bool highPrecision, std::optional<Texture::TextureFormat> format, std::optional<Texture::TextureType> textureType, std::optional<Texture::TextureWrap> textureWrap,
                                    std::optional<Texture::TextureFilter> textureFilter);
        void destroyAttachments();
        void verifyBuild();
    };
} // Kita
