#pragma once

namespace Kita {
    enum class Capability {
        DEPTH_TEST,
        CULL_FACE,
        BLEND,
        DEPTH_CLAMP,
        TEXTURE_CUBEMAP_SEAMLESS
    };

    enum class DepthFunction {
        NEVER,
        LESS,
        EQUAL,
        LEQUAL,
        GREATER,
        NOTEQUAL,
        GEQUAL,
        ALWAYS
    };

    enum class BufferType {
        COLOR,
        DEPTH
    };

    enum class ClearBit {
        COLOR,
        DEPTH,
        STENCIL
    };

    enum class CullMode {
        FRONT,
        BACK,
        FRONT_BACK
    };

    enum class DrawMode {
        POINTS,
        LINES,
        TRIANGLES
    };

    enum class BlendFunc {
        ZERO,
        ONE,
        SRC_COLOR,
        ONE_MINUS_SRC_COLOR,
        DST_COLOR,
        ONE_MINUS_DST_COLOR,
        SRC_ALPHA,
        ONE_MINUS_SRC_ALPHA,
        DST_ALPHA,
        ONE_MINUS_DST_ALPHA,
        CONSTANT_COLOR,
        ONE_MINUS_CONSTANT_COLOR,
        CONSTANT_ALPHA,
        ONE_MINUS_CONSTANT_ALPHA
    };

    enum class Extension {
        SHADER_VIEWPORT_LAYER_ARRAY
    };

    enum class ClipControlOrigin {
        LOWER_LEFT,
        UPPER_LEFT
    };

    enum class ClipControlDepth {
        NEGATIVE_ONE_TO_ONE,
        ZERO_TO_ONE
    };

    enum class Parameter {
        NUMBER_OF_EXTENSIONS,
        UNIFORM_BUFFER_OFFSET_ALIGNMENT,
        SHADER_STORAGE_BUFFER_OFFSET_ALIGNMENT
    };
}
