#include <GL/glew.h>

#include "GLSL.h"
#include "GLWindow.h"
#include "OpenGLCamera.h"
#include "textureLoader.h"
#include "Shader_Light/Lambertian_Shader.h"
#include "Shapes/Box.h"

#include <glm/gtc/type_ptr.hpp>

#include <exception>
#include <iostream>
#include <memory>


int main() {
   try {
        GLWindow window(800, 600, "Amber puzzle box");
        Texture2D boxTexture("marioblock-c.png");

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

    const auto boxVertices = unitBox.getOpenGLVertices();
    constexpr int boxStride = 6;       // x, y, z, nx, ny, nz
    constexpr int floatsPerVertex = 8; // x, y, z, nx, ny, nz, u, v

    std::vector<float> vertices;
    vertices.reserve(boxVertices.size() / boxStride * floatsPerVertex);

    for (std::size_t i = 0; i < boxVertices.size(); i += boxStride) {
        const float x = boxVertices[i];
        const float y = boxVertices[i + 1];
        const float z = boxVertices[i + 2];
        const float nx = boxVertices[i + 3];
        const float ny = boxVertices[i + 4];
        const float nz = boxVertices[i + 5];

        // The unit box goes from -1 to 1. Map height to [0, 1].
    const float height = (y + 1.0f) * 0.5f;
    float faceU = (x + 1.0f) * 0.5f;
    float faceV = height;

    // Atlas rows are counted from the top of the PNG.
    // The center tile holds the front (+Z) face.
    int column = 1;
    int row = 1;

    if (nx > 0.5f) {              // Right (+X)
        column = 2;
        faceU = (1.0f - z) * 0.5f;
    } else if (nx < -0.5f) {       // Left (-X)
        column = 0;
        faceU = (z + 1.0f) * 0.5f;
    } else if (ny > 0.5f) {        // Top (+Y)
        row = 0;
        faceV = (1.0f - z) * 0.5f;
    } else if (ny < -0.5f) {       // Bottom (-Y)
        row = 2;
        faceV = (z + 1.0f) * 0.5f;
    } else if (nz < -0.5f) {       // Back (-Z)
        row = 3;
       
        faceV = 1.0f - height;
    }

        const float u = (column * 200.0f + 0.5f + faceU * 199.0f) / 600.0f;
        const float v = 1.0f - (row * 200.0f + 0.5f + (1.0f - faceV) * 199.0f) / 800.0f;

    vertices.insert(vertices.end(), {x, y, z, nx, ny, nz, u, v});
    }

    const auto vertexCount = static_cast<GLsizei>(vertices.size() / floatsPerVertex);

        sivelab::GLSLObject shader;
        shader.addShader("puzzle.vert", sivelab::GLSLObject::VERTEX_SHADER);
        shader.addShader("texturemapping.frag", sivelab::GLSLObject::FRAGMENT_SHADER);
        shader.createProgram();

        const GLint mvpLocation = shader.createUniform("mvp");
        const GLint textureLocation = shader.createUniform("myTexture");
        const GLint cameraLocation = shader.createUniform("cameraPosWorld");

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

    glActiveTexture(GL_TEXTURE0);
    boxTexture.bind();
    glUniform1i(textureLocation, 0);

    glUniform3fv(cameraLocation, 1, glm::value_ptr(camera.position));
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