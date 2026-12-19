#include "DrawCommandBuffer.h"

#include "../../Renderer.h"

namespace Kita {
    DrawCommandBuffer::DrawCommandBuffer(const GpuBuffer::StorageType storageType, const std::vector<DrawArraysIndirectCommandProperties>& commands) :
        m_gpuBuffer(GpuBuffer::createPtr(GpuBuffer::BufferType::DRAW_COMMAND, storageType, commands.size() * sizeof(DrawArraysIndirectCommandProperties), commands.data())), m_type(Type::ARRAYS) {
    }

    DrawCommandBuffer::DrawCommandBuffer(const GpuBuffer::StorageType storageType, const std::vector<DrawElementsIndirectCommandProperties>& commands) :
        m_gpuBuffer(GpuBuffer::createPtr(GpuBuffer::BufferType::DRAW_COMMAND, storageType, commands.size() * sizeof(DrawElementsIndirectCommandProperties), commands.data())), m_type(Type::ELEMENTS) {
    }

    void DrawCommandBuffer::upload(const size_t offset, const std::vector<DrawArraysIndirectCommandProperties>& commands) {
        m_gpuBuffer->upload(offset, sizeof(DrawArraysIndirectCommandProperties) * commands.size(), commands.data());
    }

    void DrawCommandBuffer::upload(const size_t offset, const std::vector<DrawElementsIndirectCommandProperties>& commands) {
        m_gpuBuffer->upload(offset, sizeof(DrawElementsIndirectCommandProperties) * commands.size(), commands.data());
    }

    size_t DrawCommandBuffer::bind() {
        return m_gpuBuffer->bind();
    }

    DrawCommandBuffer::Type DrawCommandBuffer::getType() const {
        return m_type;
    }

    const GpuBuffer& DrawCommandBuffer::getGpuBuffer() const {
        return *m_gpuBuffer;
    }
} // Kita
