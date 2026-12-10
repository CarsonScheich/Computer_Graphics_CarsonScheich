#version 410 core

in vec3 fragPosition;
in vec3 fragNormal;
in vec2 fragUV;

uniform sampler2D albedoMap;
uniform sampler2D specularMap;
uniform vec3 cameraPosWorld;

out vec4 fragmentColor;

void main()
{
    const vec3 lightPosWorld = vec3(4.0, 5.0, 4.0);

    vec3 N = normalize(fragNormal);
    vec3 L = normalize(lightPosWorld - fragPosition);
    vec3 V = normalize(cameraPosWorld - fragPosition);
    vec3 H = normalize(L + V);

    vec3 albedo = texture(albedoMap, fragUV).rgb;
    float specularStrength = texture(specularMap, fragUV).r;

    float diffuseFactor = max(dot(N, L), 0.0);
    float specularFactor = 0.0;

    if (diffuseFactor > 0.0) {
        specularFactor = pow(max(dot(N, H), 0.0), 32.0);
    }

    vec3 ambient = 0.1 * albedo;
    vec3 diffuse = diffuseFactor * albedo;
    vec3 specular = vec3(0.6 * specularStrength * specularFactor);

    fragmentColor = vec4(ambient + diffuse + specular, 1.0);
}