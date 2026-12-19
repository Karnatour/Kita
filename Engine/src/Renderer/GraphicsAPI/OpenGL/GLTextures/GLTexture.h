#pragma once
#include <glad/glad.h>

#include "../../../../Assets/Texture.h"

namespace Kita {
    class GLTexture final : public Texture {
    public:
        ~GLTexture() override;
        std::expected<void, TextureError> createTexture(std::vector<std::filesystem::path> texturePaths, TextureType textureType, std::optional<std::pair<int, int>> resolution, std::optional<TextureFormat> format, std::optional<TextureWrap> wrap,
                                                        std::optional<TextureFilter> filter) override;
        void createBufferTypeTexture(std::pair<int, int> resolution, BufferType bufferType, bool highPrecision, std::optional<TextureFormat> format, std::optional<TextureType> textureType, std::optional<TextureWrap> wrap,
                                     std::optional<TextureFilter> filter) override;
        void createBufferTypeTextureArray(std::pair<int, int> resolution, BufferType bufferType, bool highPrecision, int layersCount, std::optional<TextureFormat> format) override;
        void bind(unsigned int position) override;
        void generateMipmaps() override;
        void generateMipmaps(int base, int max) override;
        void destroy() override;

    private:
        std::expected<void, TextureError> createSubImagesAndLoadPixels();
        std::expected<void, TextureError> setTexturesInformation();
        std::expected<void, TextureError> loadDDSTexture();
        std::expected<void, TextureError> createSkyboxTexture();
        std::expected<void, TextureError> createCubemapTexture(const std::pair<int, int>& resolution);
        GLenum getInternalFormat(bool useSRGB) const;
        GLenum getTextureFormat() const;
        void setTextureWrap(TextureWrap wrap);
        void setTextureFilter(TextureFilter filter);
    };
} // Kita
