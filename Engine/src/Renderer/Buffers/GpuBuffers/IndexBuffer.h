#pragma once
#include <vector>

#include "GpuBuffer.h"
#include "../../../Core/DllTemplate.h"

namespace Kita {
    class KITAENGINE_API IndexBuffer {
    public:
        explicit IndexBuffer(std::vector<unsigned int> indices);

        void bind();

        const std::vector<unsigned int>& getIndices() const;
        const GpuBuffer& getGpuBuffer() const;

    private:
        std::unique_ptr<GpuBuffer> m_gpuBuffer;
        std::vector<unsigned int> m_indices;
    };
}
