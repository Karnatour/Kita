#include "VertexBuffer.h"

#include "../../Renderer.h"

namespace Kita {
    VertexBuffer::VertexBuffer(VertexBufferData bufferData) :
        m_gpuBuffer(GpuBuffer::createPtr(GpuBuffer::BufferType::VERTEX, GpuBuffer::StorageType::IMMUTABLE, bufferData.getVertices().size(), bufferData.getVertices().data())), m_bufferData(std::move(bufferData)) {
    }

    void VertexBuffer::upload(const size_t offset, const std::vector<std::byte>& vertices) {
        m_gpuBuffer->upload(offset, vertices.size(), vertices.data());
    }

    void VertexBuffer::bind() {
        m_gpuBuffer->bind();
    }

    const VertexBufferData& VertexBuffer::getBufferData() const {
        return m_bufferData;
    }

    const GpuBuffer& VertexBuffer::getGpuBuffer() const {
        return *m_gpuBuffer;
    }
} // Kita
