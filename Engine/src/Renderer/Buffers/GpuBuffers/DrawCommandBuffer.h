#pragma once
#include "GpuBuffer.h"
#include "../../../Core/DllTemplate.h"
#include "../../Properties/DrawCommandProperties.h"

namespace Kita {
    class KITAENGINE_API DrawCommandBuffer {
    public:
        enum class Type {
            ARRAYS,
            ELEMENTS
        };

        DrawCommandBuffer(GpuBuffer::StorageType storageType, const std::vector<DrawArraysIndirectCommandProperties>& commands);
        DrawCommandBuffer(GpuBuffer::StorageType storageType, const std::vector<DrawElementsIndirectCommandProperties>& commands);

        void upload(size_t offset, const std::vector<DrawArraysIndirectCommandProperties>& commands);
        void upload(size_t offset, const std::vector<DrawElementsIndirectCommandProperties>& commands);
        size_t bind();

        Type getType() const;
        const GpuBuffer& getGpuBuffer() const;

    private:
        std::unique_ptr<GpuBuffer> m_gpuBuffer;
        Type m_type;
    };
} // Kita
