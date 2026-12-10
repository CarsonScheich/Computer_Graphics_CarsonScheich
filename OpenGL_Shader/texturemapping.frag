#version 410 core

in vec3 fragPosition;
in vec3 fragNormal;
in vec2 fragUV;

uniform sampler2D myTexture;
uniform vec3 cameraPosWorld;

out vec4 fragmentColor;

void main()
{
    const vec3 lightPosWorld = vec3(4.0, 5.0, 4.0);

    vec3 N = normalize(fragNormal);
    vec3 L = normalize(lightPosWorld - fragPosition);
    vec3 V = normalize(cameraPosWorld - fragPosition);
    vec3 H = normalize(L + V);

    vec3 diffuseColor = texture(myTexture, fragUV).rgb;
    float diffuseFactor = max(dot(N, L), 0.0);
    float specularFactor = 0.0;

    if (diffuseFactor > 0.0) {
        specularFactor = pow(max(dot(N, H), 0.0), 32.0);
    }

    vec3 ambient = 0.1 * diffuseColor;
    vec3 diffuse = diffuseFactor * diffuseColor;
    vec3 specular = vec3(0.25 * specularFactor);

    fragmentColor = vec4(ambient + diffuse + specular, 1.0);
}