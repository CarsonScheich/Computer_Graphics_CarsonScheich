#include <GL/glew.h>

#include "GLSL.h"
#include "GLWindow.h"
#include "OpenGLCamera.h"
#include "Shader_Light/Lambertian_Shader.h"
#include "Shapes/Box.h"

#include <glm/gtc/type_ptr.hpp>

#include <exception>
#include <iostream>
#include <memory>

int main()
{
    try {
        GLWindow window(800, 600, "Amber puzzle box");

        OpenGLCamera camera;
        camera.position = {3.0f, 2.5f, 5.0f};
        camera.forward = glm::normalize(-camera.position);
        camera.fov = 38.0f;

        Box unitBox(
            point3(-1, -1, -1),
            point3(1, 1, 1),
            color(1, 1, 1),
            std::make_shared<Lambertian>()
        );

        const auto vertices = unitBox.getOpenGLVertices();
        constexpr int floatsPerVertex = 6; // x, y, z, nx, ny, nz
        const auto vertexCount =
            static_cast<GLsizei>(vertices.size() / floatsPerVertex);

        sivelab::GLSLObject shader;
        shader.addShader("OpenGL/puzzle.vert", sivelab::GLSLObject::VERTEX_SHADER);
        shader.addShader("OpenGL/puzzle.frag", sivelab::GLSLObject::FRAGMENT_SHADER);
        shader.createProgram();

        const GLint mvpLocation = shader.createUniform("mvp");
        const GLint colorLocation = shader.createUniform("boxColor");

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

            auto drawBox = [&](glm::vec3 center, glm::vec3 halfSize, glm::vec3 tint) {
                const glm::mat4 model =
                    glm::scale(glm::translate(glm::mat4(1.0f), center), halfSize);
                const glm::mat4 mvp = viewProjection * model;

                glUniformMatrix4fv(mvpLocation, 1, GL_FALSE, glm::value_ptr(mvp));
                glUniform3fv(colorLocation, 1, glm::value_ptr(tint));
                glDrawArrays(GL_TRIANGLES, 0, vertexCount);
            };

            drawBox({0, 0, 0}, {1, 1, 1}, amber);

            // The front face is at z = 1. Each piece sticks out slightly.
auto drawMark = [&](bool onRightFace) {
    auto piece = [&](float u, float y, float halfWidth, float halfHeight) {
        constexpr float faceOffset = 1.04f;
        constexpr float halfDepth = 0.06f;

        if (onRightFace) {
            // On the +X face, moving right across the face means moving toward -Z.
            drawBox({faceOffset, y, -u}, {halfDepth, halfHeight, halfWidth}, ivory);
        } else {
            // On the +Z face, moving right means moving toward +X.
            drawBox({u, y, faceOffset}, {halfWidth, halfHeight, halfDepth}, ivory);
        }
    };

        piece( 0.00f,  0.57f, 0.41f, 0.09f);
        piece(-0.32f,  0.40f, 0.09f, 0.12f);
        piece( 0.32f,  0.35f, 0.09f, 0.20f);
        piece( 0.13f,  0.16f, 0.28f, 0.09f);
        piece(-0.06f, -0.04f, 0.09f, 0.16f);
        piece(-0.06f, -0.39f, 0.09f, 0.09f);
    };

    drawMark(false); // Front
    drawMark(true);  // Right

// A thin dark shape just above the top face gives the appearance of a slot.
    drawBox({0.0f, 1.002f, -0.18f},
            {0.35f, 0.004f, 0.036f},
            {0.30f, 0.14f, 0.035f});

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