#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;

uniform vec3 cameraPos;

uniform vec3 lightPos1;
uniform vec3 lightPos2;
uniform vec3 lightIntensity1;
uniform vec3 lightIntensity2;

// Material
uniform vec3 diffuseColor;
uniform vec3 specularColor;
uniform float shininess;
uniform bool useBlinnPhong;

layout(location = 0) out vec4 fragmentColor;

vec3 lighting(vec3 lightPosition, vec3 intensity)
{
    vec3 N = normalize(worldNormal);
    vec3 L = normalize(lightPosition - worldPosition);
    vec3 V = normalize(cameraPos - worldPosition);

    float diffuseAmount = max(dot(N, L), 0.0);
    vec3 result = diffuseColor * diffuseAmount;

    if (useBlinnPhong && diffuseAmount > 0.0)
    {
        vec3 H = normalize(L + V);
        float highlight = pow(max(dot(N, H), 0.0), shininess);

        result += specularColor * highlight;
    }

    return intensity * result;
}

void main()
{
    vec3 result = 0.1 * diffuseColor;

    result += lighting(lightPos1, lightIntensity1);
    result += lighting(lightPos2, lightIntensity2);

    fragmentColor = vec4(result, 1.0);
}