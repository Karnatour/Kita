#pragma once
#include <memory>
#include <vector>

#include "GpuBuffer.h"
#include "../../../Core/DllTemplate.h"
#include "../../Vertex/VertexBufferData.h"

namespace Kita {

    class KITAENGINE_API VertexBuffer {
    public:
        explicit VertexBuffer(VertexBufferData bufferData);

        void upload(size_t offset, const std::vector<std::byte>& vertices);
        void bind();

        const VertexBufferData& getBufferData() const;
        const GpuBuffer& getGpuBuffer() const;

    private:
        std::unique_ptr<GpuBuffer> m_gpuBuffer;
        VertexBufferData m_bufferData;
    };
} // Kita
