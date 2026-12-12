#pragma once
#include "../../../Buffers/FrameBuffer.h"

namespace Kita {
    class GLFrameBuffer final : public FrameBuffer {
    public:
        GLFrameBuffer(const std::optional<std::pair<int, int>>& resolution, std::initializer_list<AttachInfo> attachments, bool highPrecision, int layers);
        ~GLFrameBuffer() override;
        void bind() override;
        void unbind() override;
        void attachCubemapFace(const Texture& cubemapTexture, int faceIndex) override;
        void attachExternalTexture(BuffType bufferType, const Texture& texture) override;
        void resize(const std::pair<int, int>& newResolution) override;
        void clear(BuffType type, size_t target, const glm::vec4& value) override;

    private:
        void createAndAttachAttachments();
        void createAndAttachRenderBuffer(BuffType bufferType);
        void createAndAttachTexture(BuffType bufferType, bool highPrecision, std::optional<Texture::TextureFormat> format, std::optional<Texture::TextureType> textureType);
        void destroyAttachments();
        void verifyBuild();
    };
} // Kita
