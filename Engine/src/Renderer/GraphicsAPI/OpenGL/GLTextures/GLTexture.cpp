#include "GLTexture.h"

#include <glad/glad.h>
#include <stb_image.h>
#include <gli/gli.hpp>

#include "../../../../Assets/AssetImporter.h"
#include "../../../../Assets/AssetManager.h"

namespace Kita {
    namespace {
        GLenum convertTextureFormatToGL(const Texture::TextureFormat format) {
            switch (format) {
                case Texture::TextureFormat::R8:
                    return GL_R8;
                case Texture::TextureFormat::RG8:
                    return GL_RG8;
                case Texture::TextureFormat::RGB8:
                    return GL_RGB8;
                case Texture::TextureFormat::RGBA8:
                    return GL_RGBA8;
                case Texture::TextureFormat::SRGB8:
                    return GL_SRGB8;
                case Texture::TextureFormat::SRGB8_ALPHA8:
                    return GL_SRGB8_ALPHA8;
                case Texture::TextureFormat::R16:
                    return GL_R16;
                case Texture::TextureFormat::RG16:
                    return GL_RG16;
                case Texture::TextureFormat::RGB16:
                    return GL_RGB16;
                case Texture::TextureFormat::RGBA16:
                    return GL_RGBA16;
                case Texture::TextureFormat::R16F:
                    return GL_R16F;
                case Texture::TextureFormat::RG16F:
                    return GL_RG16F;
                case Texture::TextureFormat::RGB16F:
                    return GL_RGB16F;
                case Texture::TextureFormat::RGBA16F:
                    return GL_RGBA16F;
                case Texture::TextureFormat::R32F:
                    return GL_R32F;
                case Texture::TextureFormat::RG32F:
                    return GL_RG32F;
                case Texture::TextureFormat::RGB32F:
                    return GL_RGB32F;
                case Texture::TextureFormat::RGBA32F:
                    return GL_RGBA32F;
                case Texture::TextureFormat::DEPTH16:
                    return GL_DEPTH_COMPONENT16;
                case Texture::TextureFormat::DEPTH24:
                    return GL_DEPTH_COMPONENT24;
                case Texture::TextureFormat::DEPTH32F:
                    return GL_DEPTH_COMPONENT32F;
                case Texture::TextureFormat::DEPTH24_STENCIL8:
                    return GL_DEPTH24_STENCIL8;
                case Texture::TextureFormat::DEPTH32F_STENCIL8:
                    return GL_DEPTH32F_STENCIL8;
            }

            return GL_NONE;
        }
    }

    GLTexture::~GLTexture() {
        if (m_texture != 0) {
            glDeleteTextures(1, &m_texture);
        }
    }

    std::expected<void, Texture::TextureError> GLTexture::createTexture(std::vector<std::filesystem::path> texturePaths, const TextureType textureType, const std::optional<std::pair<int, int>> resolution, const std::optional<TextureFormat> format,
                                                                        const std::optional<TextureWrap> wrap, const std::optional<TextureFilter> filter) {
        m_paths = std::move(texturePaths);
        m_textureType = textureType;
        if (resolution.has_value()) {
            m_width = resolution->first;
            m_height = resolution->second;
        }

        switch (textureType) {
            case TextureType::NONE:
                KITA_ENGINE_ASSERT(false, "TextureType::NONE is not a valid selection");
            case TextureType::CUBEMAP:
            case TextureType::PREFILTER:
                return createCubemapTexture(resolution.value());
            case TextureType::SKYBOX:
                return createSkyboxTexture();
            case TextureType::DEPTH_ARRAY:
                KITA_ENGINE_ASSERT(false, "Trying to create DEPTH_ARRAY texture with createTexture() func, use createBufferTypeTextureArray() instead"); //TODO Probably merge inside here
                return std::unexpected(TextureError{.code = TextureErrorCode::PROPERTIES_MISMATCH, .errorStr = "Trying to create DEPTH_ARRAY texture with createTexture() func, use createBufferTypeTextureArray() instead"});
            case TextureType::DISPLACEMENT:
                m_highPrecision = true;
                break;
            case TextureType::ALBEDO:
            case TextureType::METALLIC_ROUGHNESS:
            case TextureType::COLOR:
            case TextureType::DEPTH:
            case TextureType::STENCIL:
            case TextureType::NORMAL:
            case TextureType::AMBIENT_OCCLUSION:
            case TextureType::OPACITY:
            case TextureType::ACCUMULATION:
            case TextureType::REVEALAGE:
            case TextureType::BRDF_LUT:
                break;
        }

        if (m_paths.empty()) {
            return std::unexpected(TextureError{.code = TextureErrorCode::EMPTY, .errorStr = std::string(magic_enum::enum_name(m_textureType))});
        }

        if (m_paths.front().extension() == ".dds") {
            return loadDDSTexture();
        }

        stbi_set_flip_vertically_on_load(true);

        if (auto result = setTexturesInformation(); !result) {
            return result;
        }

        int levels = 1;
        if (m_textureType != TextureType::ACCUMULATION && m_textureType != TextureType::REVEALAGE && m_textureType != TextureType::BRDF_LUT) {
            levels = static_cast<int>(std::floor(std::log2(std::max(m_width, m_height))) + 1);
        }
        const bool useSRGB = (textureType == TextureType::ALBEDO || textureType == TextureType::COLOR);

        const GLenum internalFormat = format.has_value() ? convertTextureFormatToGL(format.value()) : getInternalFormat(useSRGB);
        if (m_paths.size() == 1) {
            glCreateTextures(GL_TEXTURE_2D, 1, &m_texture);
            glTextureStorage2D(m_texture, levels, internalFormat, m_width, m_height);
        } else {
            glCreateTextures(GL_TEXTURE_2D_ARRAY, 1, &m_texture);
            glTextureStorage3D(m_texture, levels, internalFormat, m_width, m_height, static_cast<GLsizei>(m_paths.size()));
        }

        glObjectLabel(GL_TEXTURE, m_texture, -1, m_paths.front().string().c_str());

        setTextureWrap(wrap.value_or(TextureWrap::REPEAT));
        setTextureFilter(filter.value_or(TextureFilter::LINEAR));

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        if (!AssetKey::hasKitaPrefix(m_paths)) {
            if (auto result = createSubImagesAndLoadPixels(); !result) {
                return result;
            }
        }

        if (textureType == TextureType::ALBEDO || textureType == TextureType::COLOR || textureType == TextureType::METALLIC_ROUGHNESS || textureType == TextureType::NORMAL || textureType == TextureType::DISPLACEMENT || textureType ==
            TextureType::AMBIENT_OCCLUSION || textureType == TextureType::OPACITY) {
            glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            if (textureType == TextureType::ALBEDO || textureType == TextureType::COLOR) {
                glTextureParameterf(m_texture, GL_TEXTURE_MAX_ANISOTROPY, 16.0f);
            }
            glGenerateTextureMipmap(m_texture);
        }

        return {};
    }

    void GLTexture::createBufferTypeTexture(const std::pair<int, int> resolution, const BufferType bufferType, const bool highPrecision, const std::optional<TextureFormat> format, const std::optional<TextureType> textureType,
                                            const std::optional<TextureWrap> wrap, const std::optional<TextureFilter> filter) {
        glCreateTextures(GL_TEXTURE_2D, 1, &m_texture);
        setTextureWrap(wrap.value_or(TextureWrap::CLAMP_TO_BORDER));

        switch (bufferType) {
            case BufferType::COLOR:
                m_textureType = TextureType::COLOR;
                setTextureFilter(filter.value_or(TextureFilter::LINEAR));
                glTextureStorage2D(m_texture, 1, format.has_value() ? convertTextureFormatToGL(format.value()) : (highPrecision ? GL_RGBA32F : GL_RGBA8), resolution.first, resolution.second);
                break;
            case BufferType::DEPTH:
                m_textureType = TextureType::DEPTH;
                setTextureFilter(filter.value_or(TextureFilter::NEAREST));
                glTextureStorage2D(m_texture, 1, format.has_value() ? convertTextureFormatToGL(format.value()) : (highPrecision ? GL_DEPTH32F_STENCIL8 : GL_DEPTH24_STENCIL8), resolution.first, resolution.second);
                break;
            default:
                KITA_ENGINE_ERROR("Trying to create unsupported buffertype framebuffer texture {}", magic_enum::enum_name(bufferType));
                break;
        }

        if (textureType.has_value()) {
            m_textureType = textureType.value();
        }
    }

    void GLTexture::createBufferTypeTextureArray(const std::pair<int, int> resolution, const BufferType bufferType, const bool highPrecision, const int layersCount, const std::optional<TextureFormat> format) {
        glCreateTextures(GL_TEXTURE_2D_ARRAY, 1, &m_texture);
        glTextureParameteri(m_texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
        glTextureParameteri(m_texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
        constexpr float borderColor[] = {0.0f, 0.0f, 0.0f, 0.0f};
        glTextureParameterfv(m_texture, GL_TEXTURE_BORDER_COLOR, borderColor);

        switch (bufferType) {
            case BufferType::COLOR:
                m_textureType = TextureType::COLOR;
                glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                glTextureParameteri(m_texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                glTextureStorage3D(m_texture, 1, format.has_value() ? convertTextureFormatToGL(format.value()) : (highPrecision ? GL_RGBA32F : GL_RGBA8), resolution.first, resolution.second, layersCount);
                break;
            case BufferType::DEPTH:
                m_textureType = TextureType::DEPTH_ARRAY;
                glTextureParameteri(m_texture, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
                glTextureParameteri(m_texture, GL_TEXTURE_COMPARE_FUNC, GL_GEQUAL);
                glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                glTextureParameteri(m_texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                glTextureStorage3D(m_texture, 1, format.has_value() ? convertTextureFormatToGL(format.value()) : (highPrecision ? GL_DEPTH32F_STENCIL8 : GL_DEPTH24_STENCIL8), resolution.first, resolution.second, layersCount);
                break;
            default:
                KITA_ENGINE_ERROR("Trying to create unsupported buffertype framebuffer texture {}", magic_enum::enum_name(bufferType));
                break;
        }
    }

    void GLTexture::bind(const unsigned int position) {
        glBindTextureUnit(position, m_texture);
    }

    void GLTexture::generateMipmaps() {
        glGenerateTextureMipmap(m_texture);
        glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    }

    void GLTexture::generateMipmaps(const int base, const int max) {
        glTextureParameteri(m_texture, GL_TEXTURE_BASE_LEVEL, base);
        glTextureParameteri(m_texture, GL_TEXTURE_MAX_LEVEL, max);
        glGenerateTextureMipmap(m_texture);
        glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    }

    void GLTexture::destroy() {
        glDeleteTextures(1, &m_texture);
        m_texture = 0;
    }

    std::expected<void, Texture::TextureError> GLTexture::createSubImagesAndLoadPixels() {
        const GLenum textureFormat = getTextureFormat();
        const GLenum pixelType = m_highPrecision ? GL_UNSIGNED_SHORT : GL_UNSIGNED_BYTE;

        for (size_t i = 0; i < m_paths.size(); ++i) {
            auto& path = m_paths.at(i);

            const std::string fullPath = (AssetManager::TEXTURE_PREFIX / path.string()).string();

            const void* pixels = nullptr;
            int unused_w, unused_h, unused_ch; // stb_image would otherwise crash
            if (m_highPrecision) {
                pixels = stbi_load_16(fullPath.c_str(), &unused_w, &unused_h, &unused_ch, 0);
            } else {
                pixels = stbi_load(fullPath.c_str(), &unused_w, &unused_h, &unused_ch, 0);
            }

            if (!pixels) {
                return std::unexpected(TextureError{.code = TextureErrorCode::FILE, .errorStr = path.string()});
            }

            if (m_paths.size() == 1) {
                glTextureSubImage2D(m_texture, 0, 0, 0, m_width, m_height, textureFormat, pixelType, pixels);
            } else {
                glTextureSubImage3D(m_texture, 0, 0, 0, static_cast<GLint>(i), m_width, m_height, 1, textureFormat, pixelType, pixels);
            }
        }
        return {};
    }

    std::expected<void, Texture::TextureError> GLTexture::setTexturesInformation() {
        bool kitaPrefix = true;
        int previousNumberOfChannels = -1, previousWidth = -1, previousHeight = -1;

        for (size_t i = 0; i < m_paths.size(); ++i) {
            int numberOfChannels = 0, width = 0, height = 0;
            const auto& path = m_paths.at(i);

            if (path.string().starts_with("Kita::")) {
                continue;
            }
            kitaPrefix = false;

            const std::string fullPath = (AssetManager::TEXTURE_PREFIX / path.string()).string();

            if (stbi_info(fullPath.c_str(), &width, &height, &numberOfChannels) == 0) {
                return std::unexpected(TextureError{.code = TextureErrorCode::FILE, .errorStr = path.string()});
            }

            if (i != 0 && (previousNumberOfChannels != numberOfChannels || previousWidth != width || previousHeight != height)) {
                return std::unexpected(TextureError{.code = TextureErrorCode::PROPERTIES_MISMATCH, .errorStr = path.string()});
            }

            previousNumberOfChannels = numberOfChannels;
            previousWidth = width;
            previousHeight = height;
        }

        // Return early if the texture has KitaPrefix
        if (kitaPrefix) {
            return {};
        }

        if (previousNumberOfChannels == -1 || previousWidth == -1 || previousHeight == -1) {
            return std::unexpected(TextureError{.code = TextureErrorCode::EMPTY, .errorStr = std::string(magic_enum::enum_name(m_textureType))});
        }

        m_channels = previousNumberOfChannels;
        m_height = previousHeight;
        m_width = previousWidth;

        return {};
    }

    std::expected<void, Texture::TextureError> GLTexture::loadDDSTexture() {
        if (m_paths.size() != 1) {
            return std::unexpected(TextureError({.code = TextureErrorCode::UNSUPPORTED_TEXTURE_ARRAY_FOR_TYPE, .errorStr = m_paths.front().string()}));
        }

        auto pathStr = m_paths.front().string();
        gli::texture image = gli::load((AssetManager::TEXTURE_PREFIX / pathStr).string());
        if (image.empty()) {
            return std::unexpected(TextureError{.code = TextureErrorCode::FILE, .errorStr = pathStr});
        }

        const gli::gl gl(gli::gl::PROFILE_GL33);
        gli::gl::format format = gl.translate(image.format(), image.swizzles());

        glCreateTextures(gl.translate(image.target()), 1, &m_texture);

        glObjectLabel(GL_TEXTURE, m_texture, -1, pathStr.c_str());

        glTextureParameteri(m_texture, GL_TEXTURE_BASE_LEVEL, 0);
        glTextureParameteri(m_texture, GL_TEXTURE_MAX_LEVEL, static_cast<GLint>(image.levels() - 1));

        glTextureParameteri(m_texture, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTextureParameteri(m_texture, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTextureParameteri(m_texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, image.levels() > 1 ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);

        glTextureParameteriv(m_texture, GL_TEXTURE_SWIZZLE_RGBA, &format.Swizzles[0]);

        KITA_ENGINE_DEBUG("DDS {}: GL internal format = 0x{:X}", pathStr, static_cast<GLenum>(format.Internal));

        auto toSRGBInternalFormat = [](const gli::gl::internal_format internalFormat) {
            switch (internalFormat) {
                case gli::gl::INTERNAL_RGBA_DXT1:
                    return gli::gl::INTERNAL_SRGB_DXT1;
                case gli::gl::INTERNAL_RGBA_DXT5:
                    return gli::gl::INTERNAL_SRGB_ALPHA_DXT5;
                default:
                    return internalFormat;
            }
        };

        if (m_textureType == TextureType::ALBEDO || m_textureType == TextureType::COLOR) {
            format.Internal = toSRGBInternalFormat(format.Internal);
        }

        const glm::ivec3 extent(image.extent(0));
        glTextureStorage2D(m_texture, static_cast<GLint>(image.levels()), format.Internal, extent.x, extent.y);

        for (size_t level = 0; level < image.levels(); ++level) {
            const auto levelExtent = glm::ivec3(image.extent(level));
            glCompressedTextureSubImage2D(m_texture, static_cast<GLint>(level), 0, 0, levelExtent.x, levelExtent.y, format.Internal, static_cast<GLsizei>(image.size(level)), image.data(0, 0, level));
        }

        return {};
    }

    std::expected<void, Texture::TextureError> GLTexture::createSkyboxTexture() {
        stbi_set_flip_vertically_on_load(true);

        if (m_paths.size() != 1) {
            return std::unexpected(TextureError({.code = TextureErrorCode::UNSUPPORTED_TEXTURE_ARRAY_FOR_TYPE, .errorStr = m_paths.front().string()}));
        }

        float* image = stbi_loadf((AssetManager::TEXTURE_PREFIX / m_paths.front()).string().c_str(), &m_width, &m_height, &m_channels, 0);
        if (!image) {
            return std::unexpected(TextureError{.code = TextureErrorCode::FILE, .errorStr = m_paths.front().string()});
        }

        glCreateTextures(GL_TEXTURE_2D, 1, &m_texture);

        glTextureParameteri(m_texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTextureParameteri(m_texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTextureParameteri(m_texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glTextureStorage2D(m_texture, 1, GL_RGB32F, m_width, m_height);
        glTextureSubImage2D(m_texture, 0, 0, 0, m_width, m_height, GL_RGB, GL_FLOAT, image);

        stbi_image_free(image);

        return {};
    }

    std::expected<void, Texture::TextureError> GLTexture::createCubemapTexture(const std::pair<int, int>& resolution) {
        m_width = resolution.first;
        m_height = resolution.second;
        glCreateTextures(GL_TEXTURE_CUBE_MAP, 1, &m_texture);

        glTextureParameteri(m_texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTextureParameteri(m_texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTextureParameteri(m_texture, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
        glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTextureParameteri(m_texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        const int levels = static_cast<int>(std::floor(std::log2(std::max(m_width, m_height))) + 1);
        glTextureStorage2D(m_texture, levels, GL_RGB32F, resolution.first, resolution.second);

        return {};
    }

    GLenum GLTexture::getInternalFormat(const bool useSRGB) const {
        switch (m_channels) {
            case 1:
                return m_highPrecision ? GL_R16 : GL_R8;
            case 2:
                return m_highPrecision ? GL_RG16 : GL_RG8;
            case 3:
                return m_highPrecision ? GL_RGB16 : (useSRGB ? GL_SRGB8 : GL_RGB8);
            case 4:
                return m_highPrecision ? GL_RGBA16 : (useSRGB ? GL_SRGB8_ALPHA8 : GL_RGBA8);
            default:
                KITA_ENGINE_ASSERT(false, "[GLTexture] Unsupported number of channels while getting internalFormat");
                return GL_NONE;
        }
    }

    GLenum GLTexture::getTextureFormat() const {
        switch (m_channels) {
            case 1:
                return GL_RED;
            case 2:
                return GL_RG;
            case 3:
                return GL_RGB;
            case 4:
                return GL_RGBA;
            default:
                KITA_ENGINE_ASSERT(false, "[GLTexture] Unsupported number of channels while getting textureFormat");
                return GL_NONE;
        }
    }

    void GLTexture::setTextureWrap(const TextureWrap wrap) {
        m_textureWrap = wrap;
        constexpr float borderColor[] = {0.0f, 0.0f, 0.0f, 0.0f};

        switch (m_textureWrap) {
            case TextureWrap::CLAMP_TO_EDGE:
                glTextureParameteri(m_texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                glTextureParameteri(m_texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
                break;
            case TextureWrap::CLAMP_TO_BORDER:
                glTextureParameteri(m_texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
                glTextureParameteri(m_texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
                glTextureParameterfv(m_texture, GL_TEXTURE_BORDER_COLOR, borderColor);
                break;
            case TextureWrap::MIRRORED_REPEAT:
                glTextureParameteri(m_texture, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
                glTextureParameteri(m_texture, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
                break;
            case TextureWrap::MIRRORED_CLAMP_TO_EDGE:
                glTextureParameteri(m_texture, GL_TEXTURE_WRAP_S, GL_MIRROR_CLAMP_TO_EDGE);
                glTextureParameteri(m_texture, GL_TEXTURE_WRAP_T, GL_MIRROR_CLAMP_TO_EDGE);
                break;
            case TextureWrap::REPEAT:
                glTextureParameteri(m_texture, GL_TEXTURE_WRAP_S, GL_REPEAT);
                glTextureParameteri(m_texture, GL_TEXTURE_WRAP_T, GL_REPEAT);
                break;
        }
    }

    void GLTexture::setTextureFilter(const TextureFilter filter) {
        m_textureFilter = filter;

        switch (m_textureFilter) {
            case TextureFilter::NEAREST:
                glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
                glTextureParameteri(m_texture, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
                break;
            case TextureFilter::LINEAR:
                glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                glTextureParameteri(m_texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                break;
        }
    }
} // Kita
