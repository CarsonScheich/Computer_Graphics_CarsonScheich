#include <GL/glew.h>

#include "GLSL.h"
#include "GLWindow.h"
#include "OpenGLCamera.h"
#include "textureLoader.h"
#include "Shader_Light/Lambertian_Shader.h"
#include "Shapes/Box.h"
#include "Shapes/Sphere.h"

#include <glm/gtc/type_ptr.hpp>

#include <cmath>
#include <vector>
#include <exception>
#include <iostream>
#include <memory>


int main() {
   try {
        GLWindow window(800, 600, "Amber puzzle box");
        Texture2D earthAlbedo("earth_daymap_2k.png");
        Texture2D earthSpecular("earth_specular_map_2k.png");

        OpenGLCamera camera;
        camera.position = {3.0f, 2.5f, 5.0f};
        camera.forward = glm::normalize(-camera.position);
        camera.fov = 38.0f;

Sphere earth(point3(0, 0, 0), 1.0, color(1, 1, 1),
             std::make_shared<Lambertian>());

    const auto sphereVertices = earth.getOpenGLVertices();
    constexpr int sourceStride = 6;
    constexpr int floatsPerVertex = 8;
    constexpr float pi = 3.14159265358979323846f;

    std::vector<float> vertices;
    vertices.reserve(sphereVertices.size() / sourceStride * floatsPerVertex);

    for (std::size_t triangle = 0; triangle < sphereVertices.size();
        triangle += 3 * sourceStride) {
        glm::vec2 uv[3];
        int pole = -1;

        for (int j = 0; j < 3; ++j) {
            const auto i = triangle + j * sourceStride;
            const float nx = sphereVertices[i + 3];
            const float ny = sphereVertices[i + 4];
            const float nz = sphereVertices[i + 5];
            const float horizontal = std::hypot(nx, nz);

            uv[j] = {
                0.5f + std::atan2(nz, nx) / (2.0f * pi),
                0.5f + std::atan2(ny, horizontal) / pi
            };

        if (horizontal < 1e-6f) {
            pole = j;
        }
    }

        // Keep the U coordinates of each triangle together across the seam.
        const int first = pole < 0 ? 0 : (pole + 1) % 3;
        for (int j = 0; j < 3; ++j) {
            if (j == pole) {
              continue;
            }
         const float delta = uv[j].x - uv[first].x;
         uv[j].x -= std::round(delta);
        }

        if (pole >= 0) {
          uv[pole].x = 0.5f * (uv[(pole + 1) % 3].x + uv[(pole + 2) % 3].x);
        }

        for (int j = 0; j < 3; ++j) {
            const auto i = triangle + j * sourceStride;
            vertices.insert(vertices.end(),
                         sphereVertices.begin() + i,
                            sphereVertices.begin() + i + sourceStride);
            vertices.push_back(uv[j].x);
            vertices.push_back(uv[j].y);
        }
    }

    const auto vertexCount = static_cast<GLsizei>(vertices.size() / floatsPerVertex);

        sivelab::GLSLObject shader;
        shader.addShader("puzzle.vert", sivelab::GLSLObject::VERTEX_SHADER);
        shader.addShader("puzzle.frag", sivelab::GLSLObject::FRAGMENT_SHADER);
        shader.createProgram();

        const GLint mvpLocation = shader.createUniform("mvp");
        const GLint albedoLocation = shader.createUniform("albedoMap");
        const GLint specularLocation = shader.createUniform("specularMap");

        GLuint vao;
        GLuint vbo;
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);

        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
                     vertices.data(), GL_STATIC_DRAW);

        // The puzzle shader reads position. The stride skips the normal.
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
                              floatsPerVertex * sizeof(float), nullptr);
        glEnableVertexAttribArray(0);

        constexpr GLsizei stride = floatsPerVertex * sizeof(float);

        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
                      reinterpret_cast<const void*>(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride,
                      reinterpret_cast<const void*>(6 * sizeof(float)));
        glEnableVertexAttribArray(2);

        glEnable(GL_DEPTH_TEST);
        glClearColor(0.09f, 0.12f, 0.16f, 1.0f);

        const glm::vec3 amber{0.95f, 0.57f, 0.12f};
        const glm::vec3 ivory{1.0f, 0.95f, 0.82f};

        while (!window.shouldClose()) {
            GLint viewport[4];
            glGetIntegerv(GL_VIEWPORT, viewport);
            if (viewport[2] == 0 || viewport[3] == 0) {
                window.present();
                continue;
            }

            const float aspect = static_cast<float>(viewport[2]) / viewport[3];
            const glm::mat4 viewProjection =
                camera.getProjectionMatrix(aspect) * camera.getViewMatrix();

            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            shader.activate();
   //earth shader        
    glActiveTexture(GL_TEXTURE0);
    earthAlbedo.bind();
    glUniform1i(albedoLocation, 0);

    glActiveTexture(GL_TEXTURE1);
    earthSpecular.bind();
    glUniform1i(specularLocation, 1);
    glUniformMatrix4fv(mvpLocation, 1, GL_FALSE, glm::value_ptr(viewProjection));

    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);

         shader.deactivate();
            window.present();
}

        glDeleteBuffers(1, &vbo);
        glDeleteVertexArrays(1, &vao);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}