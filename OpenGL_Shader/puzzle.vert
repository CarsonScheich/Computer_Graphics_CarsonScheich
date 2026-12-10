#version 410 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 texCoord;

uniform mat4 mvp;

out vec3 fragPosition;
out vec3 fragNormal;
out vec2 fragUV;

void main()
{
    fragPosition = position;
    fragNormal = normal;
    fragUV = texCoord;
    gl_Position = mvp * vec4(position, 1.0);
}