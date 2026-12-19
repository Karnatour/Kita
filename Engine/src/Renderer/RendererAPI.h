#pragma once
#include "../Core/DllTemplate.h"
#include "Types/RenderingAPI.h"
#include <memory>

#include "Scene/ECS/Entity.h"
#include "Types/RendererTypes.h"

namespace Kita {
    class KITAENGINE_API RendererAPI {
    public:
        virtual ~RendererAPI() = default;
        static std::unique_ptr<RendererAPI> createPtr(RenderingAPI api);

    private:
        friend class Renderer;

        void init();
        virtual void setupDebug() = 0;

        virtual void clearColor(float red, float green, float blue, float alpha) = 0;
        virtual void clearBit(std::span<const ClearBit> bits) = 0;
        virtual void enableCapability(Capability capability) = 0;
        virtual void disableCapability(Capability capability) = 0;
        virtual void enableBufferWrite(BufferType bufferType) = 0;
        virtual void disableBufferWrite(BufferType bufferType) = 0;
        virtual void setDepthFunc(DepthFunction function) = 0;
        virtual void setCullMode(CullMode mode) = 0;
        virtual void setBlendFunc(BlendFunc functionSrc, BlendFunc functionDst) = 0;
        virtual void setBlendFuncForTarget(size_t target, BlendFunc functionSrc, BlendFunc functionDst) = 0;
        virtual void setDepthClear(double value) = 0;
        virtual void setClipControl(ClipControlOrigin origin, ClipControlDepth depth) = 0;

        virtual void drawArrays(DrawMode mode, size_t verticesCount) = 0;
        virtual void multiDrawArraysIndirect(DrawMode mode, size_t offset, size_t drawCount) = 0;

        virtual void drawElements(DrawMode mode, size_t indicesCount) = 0;
        virtual void multiDrawElementsIndirect(DrawMode mode, size_t offset, size_t drawCount) = 0;

        virtual void setViewport(std::pair<int, int> resolution) = 0;

        virtual bool isExtensionSupported(Extension extension) = 0;

        virtual bool queryParameterBool(Parameter parameter) = 0;
        virtual int queryParameterInt(Parameter parameter) = 0;
        virtual float queryParameterFloat(Parameter parameter) = 0;
        virtual double queryParameterDouble(Parameter parameter) = 0;

    };
} // Kita
