#pragma once
#include "../../RendererAPI.h"
#include <glad/glad.h>

#include "../../Vertex/VertexAttribute.h"

namespace Kita {
    class GLRendererAPI final : public RendererAPI {
    public:
        static GLenum convertBufferTypeToInternalFormat(BufferType buffer);
        static GLenum convertBufferTypeToGL(BufferType buffer);
        static GLenum convertCapabilityToGL(Capability capability);
        static GLenum convertDrawModeToGL(DrawMode drawMode);
        static GLenum convertBlendFuncToGL(BlendFunc function);
        static GLbitfield convertBitToGL(ClearBit bit);
        static GLenum convertAttributeTypeToGL(VertexAttribute::Type type);
        static GLenum convertClipControlOriginToGL(ClipControlOrigin origin);
        static GLenum convertClipControlDepthToGL(ClipControlDepth depth);
        static GLenum convertParameterToGL(Parameter parameter);

    private:
        void setupDebug() override;

        void setViewport(std::pair<int, int> resolution) override;

        void clearColor(float red, float green, float blue, float alpha) override;
        void clearBit(std::span<const ClearBit> bits) override;

        void enableCapability(Capability capability) override;
        void disableCapability(Capability capability) override;
        void enableBufferWrite(BufferType bufferType) override;
        void disableBufferWrite(BufferType bufferType) override;
        void setDepthFunc(DepthFunction function) override;
        void setDepthClear(double value) override;
        void setCullMode(CullMode mode) override;
        void setBlendFunc(BlendFunc functionSrc, BlendFunc functionDst) override;
        void setBlendFuncForTarget(size_t target, BlendFunc functionSrc, BlendFunc functionDst) override;
        void setClipControl(ClipControlOrigin origin, ClipControlDepth depth) override;

        void drawArrays(DrawMode mode, size_t verticesCount) override;
        void multiDrawArraysIndirect(DrawMode mode, size_t offset, size_t drawCount) override;

        void drawElements(DrawMode mode, size_t indicesCount) override;
        void multiDrawElementsIndirect(DrawMode mode, size_t offset, size_t drawCount) override;

        bool isExtensionSupported(Extension extension) override;

        bool queryParameterBool(Parameter parameter) override;
        int queryParameterInt(Parameter parameter) override;
        float queryParameterFloat(Parameter parameter) override;
        double queryParameterDouble(Parameter parameter) override;

        static void debugCallback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, GLchar const* message, void const* user_param);

    };
} // Kita
