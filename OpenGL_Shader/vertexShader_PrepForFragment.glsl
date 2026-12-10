#version 330 core

layout(location = 0) in vec3 in_Position;
layout(location = 1) in vec3 in_Normal;

uniform mat4 projMatrix;
uniform mat4 viewMatrix;
uniform mat4 modelMatrix;

out vec3 worldPosition;
out vec3 worldNormal;

void main()
{
    vec4 position = modelMatrix * vec4(in_Position, 1.0);

    worldPosition = position.xyz;
    worldNormal = transpose(inverse(mat3(modelMatrix))) * in_Normal;

    gl_Position = projMatrix * viewMatrix * position;
}