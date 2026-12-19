#pragma once
#include "../../../Core/DllTemplate.h"
#include "../../../Core/Time.h"
#include <unordered_map>

namespace Kita {
    class KITAENGINE_API GpuBuffer {
    public:
        enum class StorageType {
            IMMUTABLE,
            PERSISTENT
        };

        enum class BufferType {
            DRAW_COMMAND,
            INDEX,
            SHADER_STORAGE,
            UNIFORM,
            VERTEX
        };

        GpuBuffer(const GpuBuffer&) = delete;
        GpuBuffer& operator=(const GpuBuffer&) = delete;
        GpuBuffer(GpuBuffer&&) = delete;
        GpuBuffer& operator=(GpuBuffer&&) = delete;
        virtual ~GpuBuffer() = default;

        [[nodiscard]] static std::unique_ptr<GpuBuffer> createPtr(BufferType bufferType, StorageType storageType, size_t size, const void* data);
        virtual void upload(size_t offset, size_t size, const void* data) = 0;
        virtual size_t bind(std::optional<unsigned int> position = std::nullopt) = 0;

        void* getMappedPtr() const;
        unsigned int getHandle() const;
        size_t getSize() const;

    protected:
        GpuBuffer(BufferType bufferType, StorageType storageType, size_t size);

        static size_t getOffsetAlignment(BufferType bufferType);
        size_t currentCellOffset() const;

        unsigned int m_id = 0;
        size_t m_size = 0; // Size of one cell if PERSISTENT StorageType is used
        StorageType m_storageType;
        BufferType m_bufferType;
        static inline std::unordered_map<BufferType, size_t> m_alignments = {};

        static constexpr unsigned int PERSISTENT_CELL_COUNT = 3;
        void* m_mappedPtr = nullptr;
        size_t m_cellSize = 0; // m_size rounded up for offset alignment
        size_t m_cellIndex = 0;
        size_t m_lastFrame = Time::getElapsedFrames();
    };
} // Kita
