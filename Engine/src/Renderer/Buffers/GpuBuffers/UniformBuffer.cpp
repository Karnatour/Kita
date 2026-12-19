#include "UniformBuffer.h"
#include "../../Renderer.h"

namespace Kita {
    UniformBuffer::UniformBuffer(const GpuBuffer::StorageType storageType, const size_t size, const void* data) :
        m_gpuBuffer(GpuBuffer::createPtr(GpuBuffer::BufferType::UNIFORM, storageType, size, data)) {
    }

    void UniformBuffer::upload(const size_t offset, const size_t size, const void* data) {
        m_gpuBuffer->upload(offset, size, data);
    }

    void UniformBuffer::bind(unsigned int position) {
        m_gpuBuffer->bind(position);
    }

    const GpuBuffer& UniformBuffer::getGpuBuffer() const {
        return *m_gpuBuffer;
    }
} // Kita
