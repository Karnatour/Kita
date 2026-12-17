#version 460 core

const uint OPACITY = 1u << 11;

uniform uint textureState;
layout (binding = 11) uniform sampler2D opacityTex;

in vec2 texCoord;
in vec4 color;

bool hasTexture(uint flag) {
    return (textureState & flag) != 0u;
}

void main()
{
    float alpha;
    if (hasTexture(OPACITY)) {
        alpha = texture(opacityTex, texCoord).r;
    } else {
        alpha = color.a;
    }

    if (alpha < 0.5) {
        discard;
    }

}