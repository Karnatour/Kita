#include "GLGpuBuffer.h"

#include <glad/glad.h>

#include "../../../Buffers/GpuBuffers/GpuBuffer.h"

namespace Kita {
    namespace {
        GLenum convertBufferTypeToGL(const GpuBuffer::BufferType bufferType) {
            switch (bufferType) {
                case GpuBuffer::BufferType::DRAW_COMMAND:
                    return GL_DRAW_INDIRECT_BUFFER;
                case GpuBuffer::BufferType::INDEX:
                    return GL_ELEMENT_ARRAY_BUFFER;
                case GpuBuffer::BufferType::SHADER_STORAGE:
                    return GL_SHADER_STORAGE_BUFFER;
                case GpuBuffer::BufferType::UNIFORM:
                    return GL_UNIFORM_BUFFER;
                case GpuBuffer::BufferType::VERTEX:
                    return GL_ARRAY_BUFFER;
            }
            KITA_ENGINE_ERROR("Unknown bufferType when trying to convert BufferType to GL");
            return GL_NONE;
        }

        size_t alignUp(const size_t value, const size_t alignment) {
            return (value + alignment - 1) / alignment * alignment;
        }
    }

    GLGpuBuffer::GLGpuBuffer(const BufferType bufferType, const StorageType storageType, const size_t size, const void* data) :
        GpuBuffer(bufferType, storageType, size) {

        glCreateBuffers(1, &m_id);
        if (m_storageType == StorageType::IMMUTABLE) {
            glNamedBufferStorage(m_id, size, data,GL_DYNAMIC_STORAGE_BIT);
        } else if (m_storageType == StorageType::PERSISTENT) {
            m_cellSize = alignUp(m_size, getOffsetAlignment(m_bufferType));
            const size_t totalSize = m_cellSize * PERSISTENT_CELL_COUNT;

            glNamedBufferStorage(m_id, totalSize, nullptr, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);
            m_mappedPtr = glMapNamedBufferRange(m_id, 0, totalSize,GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);
            m_lastFrame = Time::getElapsedFrames();

            if (data != nullptr) {
                std::memcpy(m_mappedPtr, data, m_size);
            }
        }
    }

    GLGpuBuffer::~GLGpuBuffer() {
        if (m_id == 0) {
            return;
        }

        if (m_storageType == StorageType::PERSISTENT) {
            std::ranges::for_each(m_fences, [](const GLsync fence) { glDeleteSync(fence); });
            glUnmapNamedBuffer(m_id);
        }

        glDeleteBuffers(1, &m_id);
    }

    void GLGpuBuffer::upload(const size_t offset, const size_t size, const void* data) {
        if (offset + size > m_size) {
            KITA_ENGINE_ERROR("[GpuBuffer] Upload exceeds buffer capacity (offset: {}, size: {}, capacity: {}).", offset, size, m_size);
            return;
        }

        if (m_storageType == StorageType::IMMUTABLE) {
            glNamedBufferSubData(m_id, offset, size, data);
        } else if (m_storageType == StorageType::PERSISTENT) {
            syncToFrame();
            std::memcpy(static_cast<std::byte*>(m_mappedPtr) + currentCellOffset() + offset, data, size);
        }
    }

    size_t GLGpuBuffer::bind(const std::optional<unsigned int> position) {
        const auto target = convertBufferTypeToGL(m_bufferType);

        if (m_storageType == StorageType::IMMUTABLE) {
            if (position.has_value()) {
                glBindBufferBase(target, position.value(), m_id);
            } else {
                glBindBuffer(target, m_id);
            }
        } else if (m_storageType == StorageType::PERSISTENT) {
            syncToFrame();
            const size_t offset = currentCellOffset();

            if (position.has_value()) {
                glBindBufferRange(target, position.value_or(0), m_id, static_cast<GLintptr>(offset), static_cast<GLsizeiptr>(m_size));
            } else {
                // Return offset for non indexed persistent buffers
                glBindBuffer(target, m_id);
                return offset;
            }
        }

        return 0;
    }

    void GLGpuBuffer::syncToFrame() {
        const size_t frame = Time::getElapsedFrames();
        // Only switch cells once per frame
        if (frame == m_lastFrame) {
            return;
        }
        m_lastFrame = frame;

        // Should be already deleted, but just in case
        if (m_fences[m_cellIndex]) {
            glDeleteSync(m_fences[m_cellIndex]);
        }
        // Add fence to this cell
        m_fences[m_cellIndex] = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);

        // Advance to next cell
        m_cellIndex = (m_cellIndex + 1) % PERSISTENT_CELL_COUNT;

        // Before we write into new cell, if GPU is still not finished with this cell, stall CPU
        if (const GLsync fence = m_fences[m_cellIndex]) {
            GLenum result;
            do {
                result = glClientWaitSync(fence, GL_SYNC_FLUSH_COMMANDS_BIT, 1000000); // wait up to 1 ms per attempt
                if (result == GL_WAIT_FAILED) {
                    KITA_ENGINE_ERROR("[GpuBuffer] glClientWaitSync failed buffer id: {}", m_id);
                }
            }
            while (result == GL_TIMEOUT_EXPIRED); // Keep waiting until the fence is signaled

            // GPU finished the work, so remove fence
            glDeleteSync(fence);
            m_fences[m_cellIndex] = nullptr;
        }
    }

    void* GLGpuBuffer::getWritePtr() {
        if (m_storageType != StorageType::PERSISTENT) {
            return nullptr;
        }

        syncToFrame();
        return static_cast<std::byte*>(m_mappedPtr) + currentCellOffset();
    }

} // Kita
