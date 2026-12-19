#pragma once
#include <glad/glad.h>

#include "../../../Buffers/GpuBuffers/GpuBuffer.h"

namespace Kita {
    class GLGpuBuffer final : public GpuBuffer {
    public:
        GLGpuBuffer(BufferType bufferType, StorageType storageType, size_t size, const void* data);
        ~GLGpuBuffer() override;

        void upload(size_t offset, size_t size, const void* data) override;
        size_t bind(std::optional<unsigned int> position = std::nullopt) override;

    private:
        void syncToFrame();
        void* getWritePtr();

        std::array<GLsync, PERSISTENT_CELL_COUNT> m_fences = {};
    };
} // Kita
