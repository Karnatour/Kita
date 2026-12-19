#include "ShaderStorageBuffer.h"

#include "../../Renderer.h"

namespace Kita {
    ShaderStorageBuffer::ShaderStorageBuffer(const GpuBuffer::StorageType storageType, const size_t size, const void* data) :
        m_gpuBuffer(GpuBuffer::createPtr(GpuBuffer::BufferType::SHADER_STORAGE, storageType, size, data)) {
    }

    void ShaderStorageBuffer::upload(const size_t offset, const size_t size, const void* data) {
        m_gpuBuffer->upload(offset,size,data);
    }

    void ShaderStorageBuffer::bind(unsigned int position) {
        m_gpuBuffer->bind(position);
    }

    const GpuBuffer& ShaderStorageBuffer::getGpuBuffer() const {
        return *m_gpuBuffer;
    }
} // Kita
