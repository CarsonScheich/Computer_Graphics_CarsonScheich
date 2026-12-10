#version 410 core

uniform vec3 boxColor;

out vec4 fragmentColor;

void main()
{
    fragmentColor = vec4(boxColor, 1.0);
}