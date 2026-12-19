#include "IndexBuffer.h"
#include "../../Renderer.h"

namespace Kita {
    IndexBuffer::IndexBuffer(std::vector<unsigned int> indices) :
        m_gpuBuffer(GpuBuffer::createPtr(GpuBuffer::BufferType::INDEX, GpuBuffer::StorageType::IMMUTABLE, sizeof(unsigned int) * indices.size(), indices.data())), m_indices(std::move(indices)) {
    }

    void IndexBuffer::bind() {
        m_gpuBuffer->bind();
    }

    const std::vector<unsigned int>& IndexBuffer::getIndices() const {
        return m_indices;
    }

    const GpuBuffer& IndexBuffer::getGpuBuffer() const {
        return *m_gpuBuffer;
    }
}
