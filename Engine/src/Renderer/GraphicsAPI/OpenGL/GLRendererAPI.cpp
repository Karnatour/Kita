#include "GLRendererAPI.h"
#include "../../Scene/ECS/Entity.h"
#include <glad/glad.h>
#include <magic_enum/magic_enum.hpp>

namespace Kita {
    GLenum GLRendererAPI::convertBufferTypeToInternalFormat(const BufferType buffer) {
        switch (buffer) {
            case BufferType::COLOR:
                return GL_RGBA8;
            case BufferType::DEPTH:
                return GL_DEPTH24_STENCIL8;
            default:
                KITA_ENGINE_ERROR("Unknown bufferType when trying to convert BufferType to GL Internal format");
                return GL_NONE;
        }
    }

    GLenum GLRendererAPI::convertBufferTypeToGL(const BufferType buffer) {
        switch (buffer) {
            case BufferType::COLOR:
                return GL_COLOR;
            case BufferType::DEPTH:
                return GL_DEPTH;
            default:
                KITA_ENGINE_ERROR("Unknown bufferType when trying to convert BufferType to GL");
                return GL_NONE;
        }
    }

    GLenum GLRendererAPI::convertCapabilityToGL(const Capability capability) {
        switch (capability) {
            case Capability::DEPTH_TEST:
                return GL_DEPTH_TEST;
            case Capability::CULL_FACE:
                return GL_CULL_FACE;
            case Capability::BLEND:
                return GL_BLEND;
            case Capability::DEPTH_CLAMP:
                return GL_DEPTH_CLAMP;
            case Capability::TEXTURE_CUBEMAP_SEAMLESS:
                return GL_TEXTURE_CUBE_MAP_SEAMLESS;
            default:
                KITA_ENGINE_ERROR("Trying to convert unknown capability to GL variation {} ", magic_enum::enum_name(capability));
                return GL_NONE;
        }
    }

    GLenum GLRendererAPI::convertDrawModeToGL(const DrawMode drawMode) {
        switch (drawMode) {
            case DrawMode::POINTS:
                return GL_POINTS;
            case DrawMode::LINES:
                return GL_LINES;
            case DrawMode::TRIANGLES:
                return GL_TRIANGLES;
            default:
                KITA_ENGINE_ERROR("Trying to convert unknown capability to GL variation {} ", magic_enum::enum_name(drawMode));
                return GL_NONE;
        }
    }

    GLenum GLRendererAPI::convertBlendFuncToGL(const BlendFunc function) {
        switch (function) {
            case BlendFunc::ZERO:
                return GL_ZERO;
            case BlendFunc::ONE:
                return GL_ONE;
            case BlendFunc::SRC_COLOR:
                return GL_SRC_COLOR;
            case BlendFunc::ONE_MINUS_SRC_COLOR:
                return GL_ONE_MINUS_SRC_COLOR;
            case BlendFunc::DST_COLOR:
                return GL_DST_COLOR;
            case BlendFunc::ONE_MINUS_DST_COLOR:
                return GL_ONE_MINUS_DST_COLOR;
            case BlendFunc::SRC_ALPHA:
                return GL_SRC_ALPHA;
            case BlendFunc::ONE_MINUS_SRC_ALPHA:
                return GL_ONE_MINUS_SRC_ALPHA;
            case BlendFunc::DST_ALPHA:
                return GL_DST_ALPHA;
            case BlendFunc::ONE_MINUS_DST_ALPHA:
                return GL_ONE_MINUS_DST_ALPHA;
            case BlendFunc::CONSTANT_COLOR:
                return GL_CONSTANT_COLOR;
            case BlendFunc::ONE_MINUS_CONSTANT_COLOR:
                return GL_ONE_MINUS_CONSTANT_COLOR;
            case BlendFunc::CONSTANT_ALPHA:
                return GL_CONSTANT_ALPHA;
            case BlendFunc::ONE_MINUS_CONSTANT_ALPHA:
                return GL_ONE_MINUS_CONSTANT_ALPHA;
            default:
                KITA_ENGINE_ERROR("Trying to convert unknown blend function to GL variation {} ", magic_enum::enum_name(function));
                return GL_NONE;
        }
    }

    GLbitfield GLRendererAPI::convertBitToGL(const ClearBit bit) {
        switch (bit) {
            case ClearBit::COLOR:
                return GL_COLOR_BUFFER_BIT;
            case ClearBit::DEPTH:
                return GL_DEPTH_BUFFER_BIT;
            case ClearBit::STENCIL:
                return GL_STENCIL_BUFFER_BIT;
            default:
                KITA_ENGINE_ERROR("Trying to convert unknown capability to GL variation {} ", magic_enum::enum_name(bit));
                return GL_NONE;
        }
    }

    GLenum GLRendererAPI::convertAttributeTypeToGL(const VertexAttribute::Type type) {
        switch (type) {
            case VertexAttribute::Type::BYTE:
                return GL_BYTE;
            case VertexAttribute::Type::SHORT:
                return GL_SHORT;
            case VertexAttribute::Type::FLOAT:
                return GL_FLOAT;
            default:
                KITA_ENGINE_ERROR("Trying to convert unknown capability to GL variation {} ", magic_enum::enum_name(type));
                return GL_NONE;
        }
    }

    GLenum GLRendererAPI::convertClipControlOriginToGL(const ClipControlOrigin origin) {
        switch (origin) {
            case ClipControlOrigin::LOWER_LEFT:
                return GL_LOWER_LEFT;
            case ClipControlOrigin::UPPER_LEFT:
                return GL_UPPER_LEFT;
            default:
                KITA_ENGINE_ERROR("Trying to convert unknown ClipControlOrigin to GL variation {} ", magic_enum::enum_name(origin));
                return GL_NONE;
        }
    }

    GLenum GLRendererAPI::convertClipControlDepthToGL(const ClipControlDepth depth) {
        switch (depth) {
            case ClipControlDepth::NEGATIVE_ONE_TO_ONE:
                return GL_NEGATIVE_ONE_TO_ONE;
            case ClipControlDepth::ZERO_TO_ONE:
                return GL_ZERO_TO_ONE;
            default:
                KITA_ENGINE_ERROR("Trying to convert unknown ClipControlDepth to GL variation {} ", magic_enum::enum_name(depth));
                return GL_NONE;
        }
    }

    GLenum GLRendererAPI::convertParameterToGL(const Parameter parameter) {
        switch (parameter) {
            case Parameter::NUMBER_OF_EXTENSIONS:
                return GL_NUM_EXTENSIONS;
            case Parameter::UNIFORM_BUFFER_OFFSET_ALIGNMENT:
                return GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT;
            case Parameter::SHADER_STORAGE_BUFFER_OFFSET_ALIGNMENT:
                return GL_SHADER_STORAGE_BUFFER_OFFSET_ALIGNMENT;
            default:
                KITA_ENGINE_ERROR("Trying to convert unknown Parameter to GL variation {} ", magic_enum::enum_name(parameter));
                return GL_NONE;

        }
    }

    void GLRendererAPI::setupDebug() {
        glEnable(GL_DEBUG_OUTPUT);
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        glDebugMessageCallback(debugCallback, nullptr);
        KITA_ENGINE_DEBUG("OpenGL Debug callback function has been set");
    }

    void GLRendererAPI::setViewport(const std::pair<int, int> resolution) {
        glViewport(0, 0, resolution.first, resolution.second);
    }

    void GLRendererAPI::clearColor(const float red, const float green, const float blue, const float alpha) {
        glClearColor(red, green, blue, alpha);
    }

    void GLRendererAPI::clearBit(const std::span<const ClearBit> bits) {
        GLbitfield mask = 0;
        for (const auto bit : bits) {
            mask |= convertBitToGL(bit);
        }
        glClear(mask);
    }

    void GLRendererAPI::enableCapability(const Capability capability) {
        glEnable(convertCapabilityToGL(capability));
    }

    void GLRendererAPI::disableCapability(const Capability capability) {
        glDisable(convertCapabilityToGL(capability));
    }

    void GLRendererAPI::enableBufferWrite(const BufferType bufferType) {
        switch (bufferType) {
            case BufferType::COLOR:
                //Enable all channels
                glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_TRUE);
                break;
            case BufferType::DEPTH:
                glDepthMask(GL_TRUE);
                glStencilMask(GL_TRUE);
                break;
        }
    }

    void GLRendererAPI::disableBufferWrite(const BufferType bufferType) {
        switch (bufferType) {
            case BufferType::COLOR:
                //Disable all channels
                glColorMask(GL_FALSE,GL_FALSE,GL_FALSE,GL_FALSE);
                break;
            case BufferType::DEPTH:
                glDepthMask(GL_FALSE);
                glStencilMask(GL_FALSE);
                break;
        }
    }

    void GLRendererAPI::setDepthFunc(const DepthFunction function) {
        switch (function) {
            case DepthFunction::NEVER:
                glDepthFunc(GL_NEVER);
                break;
            case DepthFunction::LESS:
                glDepthFunc(GL_LESS);
                break;
            case DepthFunction::EQUAL:
                glDepthFunc(GL_EQUAL);
                break;
            case DepthFunction::LEQUAL:
                glDepthFunc(GL_LEQUAL);
                break;
            case DepthFunction::GREATER:
                glDepthFunc(GL_GREATER);
                break;
            case DepthFunction::NOTEQUAL:
                glDepthFunc(GL_NOTEQUAL);
                break;
            case DepthFunction::GEQUAL:
                glDepthFunc(GL_GEQUAL);
                break;
            case DepthFunction::ALWAYS:
                glDepthFunc(GL_ALWAYS);
                break;
        }
    }

    void GLRendererAPI::setDepthClear(const double value) {
        glClearDepth(value);
    }

    void GLRendererAPI::setCullMode(const CullMode mode) {
        switch (mode) {
            case CullMode::FRONT:
                glCullFace(GL_FRONT);
                break;
            case CullMode::BACK:
                glCullFace(GL_BACK);
                break;
            case CullMode::FRONT_BACK:
                glCullFace(GL_FRONT_AND_BACK);
                break;
        }
    }

    void GLRendererAPI::setBlendFunc(const BlendFunc functionSrc, const BlendFunc functionDst) {
        glBlendFunc(convertBlendFuncToGL(functionSrc), convertBlendFuncToGL(functionDst));
    }

    void GLRendererAPI::setBlendFuncForTarget(const size_t target, const BlendFunc functionSrc, const BlendFunc functionDst) {
        glBlendFunci(static_cast<GLuint>(target), convertBlendFuncToGL(functionSrc), convertBlendFuncToGL(functionDst));
    }

    void GLRendererAPI::setClipControl(const ClipControlOrigin origin, const ClipControlDepth depth) {
        glClipControl(convertClipControlOriginToGL(origin), convertClipControlDepthToGL(depth));
    }

    void GLRendererAPI::drawArrays(const DrawMode mode, const size_t verticesCount) {
        KITA_ENGINE_PROFILE("Draw Arrays");

        glDrawArrays(convertDrawModeToGL(mode), 0, static_cast<GLsizei>(verticesCount));
    }

    void GLRendererAPI::multiDrawArraysIndirect(const DrawMode mode, const size_t offset, const size_t drawCount) {
        KITA_ENGINE_PROFILE("Multi Draw Arrays Indirect");

        glMultiDrawArraysIndirect(convertDrawModeToGL(mode), reinterpret_cast<const void*>(offset), static_cast<GLsizei>(drawCount), 0);
    }

    void GLRendererAPI::drawElements(const DrawMode mode, const size_t indicesCount) {
        KITA_ENGINE_PROFILE("Draw Elements");

        glDrawElements(convertDrawModeToGL(mode), static_cast<GLsizei>(indicesCount),GL_UNSIGNED_INT, nullptr);
    }

    void GLRendererAPI::multiDrawElementsIndirect(const DrawMode mode, const size_t offset, const size_t drawCount) {
        KITA_ENGINE_PROFILE("Multi Draw Elements Indirect");

        glMultiDrawElementsIndirect(convertDrawModeToGL(mode),GL_UNSIGNED_INT, reinterpret_cast<const void*>(offset), static_cast<GLsizei>(drawCount), 0);
    }

    bool GLRendererAPI::isExtensionSupported(const Extension extension) {
        std::string extensionName;
        switch (extension) {
            case Extension::SHADER_VIEWPORT_LAYER_ARRAY:
                extensionName = "GL_ARB_shader_viewport_layer_array";
                break;
        }

        const GLint numExtensions = static_cast<GLint>(queryParameterInt(Parameter::NUMBER_OF_EXTENSIONS));
        for (GLint i = 0; i < numExtensions; i++) {
            if (extensionName == std::string(reinterpret_cast<const char*>(glGetStringi(GL_EXTENSIONS, i)))) {
                return true;
            }
        }

        return false;
    }

    bool GLRendererAPI::queryParameterBool(const Parameter parameter) {
        GLboolean result;
        glGetBooleanv(convertParameterToGL(parameter), &result);
        return result == GL_TRUE;
    }

    int GLRendererAPI::queryParameterInt(const Parameter parameter) {
        GLint result;
        glGetIntegerv(convertParameterToGL(parameter), &result);
        return static_cast<int>(result);
    }

    float GLRendererAPI::queryParameterFloat(const Parameter parameter) {
        GLfloat result;
        glGetFloatv(convertParameterToGL(parameter), &result);
        return static_cast<float>(result);
    }

    double GLRendererAPI::queryParameterDouble(const Parameter parameter) {
        GLdouble result;
        glGetDoublev(convertParameterToGL(parameter), &result);
        return static_cast<double>(result);
    }

    void GLRendererAPI::debugCallback(GLenum source, GLenum type, GLuint id, const GLenum severity, GLsizei /*length*/, GLchar const* message, void const* /*user_param*/) {
        if (type == GL_DEBUG_TYPE_PUSH_GROUP || type == GL_DEBUG_TYPE_POP_GROUP) {
            return;
        }

        auto const srcMsg = [source]() {
            switch (source) {
                case GL_DEBUG_SOURCE_API:
                    return "API";
                case GL_DEBUG_SOURCE_WINDOW_SYSTEM:
                    return "WINDOW SYSTEM";
                case GL_DEBUG_SOURCE_SHADER_COMPILER:
                    return "SHADER COMPILER";
                case GL_DEBUG_SOURCE_THIRD_PARTY:
                    return "THIRD PARTY";
                case GL_DEBUG_SOURCE_APPLICATION:
                    return "APPLICATION";
                case GL_DEBUG_SOURCE_OTHER:
                    return "OTHER";
                default:
                    KITA_ENGINE_WARN("Undefined OpenGL debug source");
                    return "UNKOWN GL SOURCE";
            }
        }();

        auto const typeMsg = [type]() {
            switch (type) {
                case GL_DEBUG_TYPE_ERROR:
                    return "ERROR";
                case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR:
                    return "DEPRECATED_BEHAVIOR";
                case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:
                    return "UNDEFINED_BEHAVIOR";
                case GL_DEBUG_TYPE_PORTABILITY:
                    return "PORTABILITY";
                case GL_DEBUG_TYPE_PERFORMANCE:
                    return "PERFORMANCE";
                case GL_DEBUG_TYPE_MARKER:
                    return "MARKER";
                case GL_DEBUG_TYPE_OTHER:
                    return "OTHER";
                default:
                    KITA_ENGINE_WARN("Undefined OpenGL debug type");
                    return "UNKOWN GL TYPE";
            }
        }();

        switch (severity) {
            case GL_DEBUG_SEVERITY_NOTIFICATION:
                KITA_ENGINE_DEBUG("{} {} {} {}", srcMsg, typeMsg, id, message);
                break;
            case GL_DEBUG_SEVERITY_LOW:
                KITA_ENGINE_INFO("{} {} {} {}", srcMsg, typeMsg, id, message);
                break;
            case GL_DEBUG_SEVERITY_MEDIUM:
                KITA_ENGINE_WARN("{} {} {} {}", srcMsg, typeMsg, id, message);
                break;
            case GL_DEBUG_SEVERITY_HIGH:
                KITA_ENGINE_ERROR("{} {} {} {}", srcMsg, typeMsg, id, message);
                KITA_ENGINE_ASSERT(false, "OpenGL High severiy error");
                break;
            default:
                KITA_ENGINE_WARN("Undefined OpenGL debug severity");
                break;
        }
    }
} // Kita
