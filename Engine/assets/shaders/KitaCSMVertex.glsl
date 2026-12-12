#version 460 core
#extension GL_ARB_shader_viewport_layer_array : require

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec2 aTex;

layout (std140, binding = 1) uniform DirectionalShadowUBO {
    mat4 lightSpaceMatrices[MAX_CASCADES];
    vec4 cascadeSplitDistances[MAX_CASCADES];// distance | radius | depthPerUnit | padding
    ivec4 params;// cascadeCount | unused | unused | unused
} directionalShadow;

uniform mat4 model;
uniform int cascadeIndex;

out vec4 color;
out vec2 texCoord;

void main() {
    gl_Position = directionalShadow.lightSpaceMatrices[cascadeIndex] * model * vec4(aPos, 1.0);
    gl_Layer = cascadeIndex;
    color = aColor;
    texCoord = aTex;
}