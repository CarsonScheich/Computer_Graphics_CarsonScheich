#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct OpenGLCamera {
    glm::vec3 position{3.0f, 2.5f, 6.0f};
    glm::vec3 forward = glm::normalize(
    glm::vec3(-3.0f, -1.7f, -7.0f));
    glm::vec3 up{0.0f, 1.0f, 0.0f};

    float fov = 53.1301f;
    float nearPlane = 0.1f;
    float farPlane = 100.0f;

    glm::mat4 getViewMatrix() const {
        return glm::lookAt(position, position + forward, up);
    }

    glm::mat4 getProjectionMatrix(float aspect) const {
        return glm::perspective(
            glm::radians(fov),
            aspect,
            nearPlane,
            farPlane
        );
    }

    glm::vec3 right() const {
        return glm::normalize(glm::cross(forward, up));
    }
};