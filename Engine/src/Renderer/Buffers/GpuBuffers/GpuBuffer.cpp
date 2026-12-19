#include "GpuBuffer.h"

#include "../../Renderer.h"
#include "../../../Core/Engine.h"
#include "../../GraphicsAPI/OpenGL/GLBuffers/GLGpuBuffer.h"

namespace Kita {
    std::unique_ptr<GpuBuffer> GpuBuffer::createPtr(BufferType bufferType, StorageType storageType, size_t size, const void* data) {
        switch (Renderer::getAPI()) {
            case RenderingAPI::OPENGL:
                return std::make_unique<GLGpuBuffer>(bufferType, storageType, size, data);
            case RenderingAPI::NONE:
                KITA_ENGINE_ASSERT(false, "RenderingAPI::NONE is not a valid selection");
                return nullptr;
            default:
                KITA_ENGINE_ASSERT(false, "Unknown or unsupported RenderingAPI");
                return nullptr;
        }
    }

    void* GpuBuffer::getMappedPtr() const {
        KITA_ENGINE_ASSERT(m_storageType == StorageType::IMMUTABLE, "[GpuBuffer] Trying to get mapped pointer, while storage type is set to IMMUTABLE");

        return m_mappedPtr;
    }

    unsigned int GpuBuffer::getHandle() const {
        return m_id;
    }

    size_t GpuBuffer::getSize() const {
        return m_size;
    }

    GpuBuffer::GpuBuffer(const BufferType bufferType, const StorageType storageType, const size_t size) :
        m_size(size), m_storageType(storageType), m_bufferType(bufferType) {
        if (m_alignments.empty()) {
            const auto& renderer = Engine::getEngine()->getRenderer();

            m_alignments.emplace(BufferType::DRAW_COMMAND, 1);
            m_alignments.emplace(BufferType::SHADER_STORAGE, renderer.queryParameterInt(Parameter::SHADER_STORAGE_BUFFER_OFFSET_ALIGNMENT));
            m_alignments.emplace(BufferType::UNIFORM, renderer.queryParameterInt(Parameter::UNIFORM_BUFFER_OFFSET_ALIGNMENT));
        }
    }

    size_t GpuBuffer::getOffsetAlignment(const BufferType bufferType) {
        const auto it = m_alignments.find(bufferType);
        return it != m_alignments.end() ? it->second : 1;
    }

    size_t GpuBuffer::currentCellOffset() const {
        return m_cellIndex * m_cellSize;
    }
} // Kita
