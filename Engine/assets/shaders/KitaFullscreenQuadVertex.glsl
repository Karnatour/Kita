#version 460 core
layout (location = 0) in vec2 aPos;
layout (location = 2) in vec2 aTex;

out vec2 texCoord;

uniform mat4 model;

void main()
{
    gl_Position = model * vec4(aPos.x, aPos.y, 0.0, 1.0);
    texCoord = aTex;
}