#pragma once
#include "../../../Core/DllTemplate.h"
#include <memory>

#include "GpuBuffer.h"

namespace Kita {
    class KITAENGINE_API ShaderStorageBuffer {
    public:
        ShaderStorageBuffer(GpuBuffer::StorageType storageType, size_t size, const void* data);

        void upload(size_t offset, size_t size, const void* data);
        void bind(unsigned int position);

        const GpuBuffer& getGpuBuffer() const;

    private:
        std::unique_ptr<GpuBuffer> m_gpuBuffer;
    };
} // Kita
