#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "GLSL.h"
#include "GLWindow.h"
#include "OpenGLCamera.h"
#include "textureLoader.h"

#include <glm/gtc/type_ptr.hpp>

#include <algorithm>
#include <cmath>
#include <exception>
#include <iostream>
#include <vector>

namespace {

constexpr float atlasWidth = 241.0f;
constexpr float atlasHeight = 430.0f;

struct Tile {
    int left, top, right, bottom;
};

void addQuad(std::vector<float>& vertices,
             const glm::vec3& bottomLeft, const glm::vec3& bottomRight,
             const glm::vec3& topRight, const glm::vec3& topLeft,
             Tile tile)
{
    
    const float u0 = (tile.left + 0.5f) / atlasWidth;
    const float u1 = (tile.right - 0.5f) / atlasWidth;
    const float v0 = 1.0f - (tile.bottom - 0.5f) / atlasHeight;
    const float v1 = 1.0f - (tile.top + 0.5f) / atlasHeight;

    const auto addVertex = [&](const glm::vec3& position, float u, float v) {
        vertices.insert(vertices.end(), {position.x, position.y, position.z, u, v});
    };

    addVertex(bottomLeft, u0, v0);
    addVertex(bottomRight, u1, v0);
    addVertex(topRight, u1, v1);

    addVertex(bottomLeft, u0, v0);
    addVertex(topRight, u1, v1);
    addVertex(topLeft, u0, v1);
}

} 

int main(int argc, char** argv)
{
    try {
        GLWindow window(1000, 700, "Mario Castle");
        GLFWwindow* handle = glfwGetCurrentContext();

        Texture2D atlas(argc > 1 ? argv[1] : "castle_atlas.png");

        //{left, top, right, bottom}
        constexpr Tile wall{4, 72, 66, 135};
        constexpr Tile floor{3, 138, 35, 170};
        constexpr Tile ceiling{72, 172, 102, 203};
        constexpr Tile door{89, 275, 120, 335};
        constexpr Tile leftFrame{4, 206, 65, 270};
        constexpr Tile rightFrame{139, 138, 204, 203};

        constexpr float halfWidth = 6.0f;
        constexpr float halfLength = 8.0f;
        constexpr float roomHeight = 4.0f;

        std::vector<float> vertices;

        // Each floor and ceiling 
        for (int x = -6; x < 6; x += 2) {
            for (int z = -8; z < 8; z += 2) {
                const float x0 = static_cast<float>(x);
                const float z0 = static_cast<float>(z);

                addQuad(vertices,
                        {x0, 0, z0 + 2}, {x0 + 2, 0, z0 + 2},
                        {x0 + 2, 0, z0}, {x0, 0, z0}, floor);

                addQuad(vertices,
                        {x0, roomHeight, z0}, {x0 + 2, roomHeight, z0},
                        {x0 + 2, roomHeight, z0 + 2},
                        {x0, roomHeight, z0 + 2}, ceiling);
            }
        }

        // Back, front, left, and right walls.
        addQuad(vertices,
                {-halfWidth, 0, -halfLength}, {halfWidth, 0, -halfLength},
                {halfWidth, roomHeight, -halfLength},
                {-halfWidth, roomHeight, -halfLength}, wall);

        addQuad(vertices,
                {halfWidth, 0, halfLength}, {-halfWidth, 0, halfLength},
                {-halfWidth, roomHeight, halfLength},
                {halfWidth, roomHeight, halfLength}, wall);

        addQuad(vertices,
                {-halfWidth, 0, halfLength}, {-halfWidth, 0, -halfLength},
                {-halfWidth, roomHeight, -halfLength},
                {-halfWidth, roomHeight, halfLength}, wall);

        addQuad(vertices,
                {halfWidth, 0, -halfLength}, {halfWidth, 0, halfLength},
                {halfWidth, roomHeight, halfLength},
                {halfWidth, roomHeight, -halfLength}, wall);

       
        constexpr float panelZ = -halfLength + 0.01f;

        addQuad(vertices,
                {-0.8f, 0, panelZ}, {0.8f, 0, panelZ},
                {0.8f, 3.1f, panelZ}, {-0.8f, 3.1f, panelZ}, door);

        addQuad(vertices,
                {-4.4f, 1.1f, panelZ}, {-2.2f, 1.1f, panelZ},
                {-2.2f, 3.3f, panelZ}, {-4.4f, 3.3f, panelZ}, leftFrame);

        addQuad(vertices,
                {2.2f, 1.1f, panelZ}, {4.4f, 1.1f, panelZ},
                {4.4f, 3.3f, panelZ}, {2.2f, 3.3f, panelZ}, rightFrame);

        sivelab::GLSLObject shader;
        shader.addShader("mario_vertex.glsl", sivelab::GLSLObject::VERTEX_SHADER);
        shader.addShader("mario_castle.frag", sivelab::GLSLObject::FRAGMENT_SHADER);
        shader.createProgram();
        shader.activate();

        const GLint matrixLocation = shader.createUniform("viewProjection");
        const GLint atlasLocation = shader.createUniform("atlas");

        glActiveTexture(GL_TEXTURE0);
        atlas.bind();
        glUniform1i(atlasLocation, 0);

        GLuint vao;
        GLuint vbo;
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);
        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
                     vertices.data(), GL_STATIC_DRAW);

        
        constexpr int floatsPerVertex = 5;
        constexpr GLsizei stride = floatsPerVertex * sizeof(float);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride,
                              reinterpret_cast<const void*>(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glEnable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

        OpenGLCamera camera;
        camera.position = {0.0f, 1.65f, 5.7f};
        float yaw = 0.0f;
        double lastTime = glfwGetTime();

        const auto held = [&](int key) {
            return glfwGetKey(handle, key) == GLFW_PRESS;
        };

        const auto vertexCount =
            static_cast<GLsizei>(vertices.size() / floatsPerVertex);

        while (!window.shouldClose()) {
            const double now = glfwGetTime();
            const float dt = static_cast<float>(std::min(now - lastTime, 0.05));
            lastTime = now;

            if (held(GLFW_KEY_ESCAPE)) glfwSetWindowShouldClose(handle, GLFW_TRUE);
            if (held(GLFW_KEY_LEFT)) yaw -= 1.5f * dt;
            if (held(GLFW_KEY_RIGHT)) yaw += 1.5f * dt;
            camera.forward = {std::sin(yaw), 0.0f, -std::cos(yaw)};

            const float step = 3.5f * dt;
            if (held(GLFW_KEY_W)) camera.position += camera.forward * step;
            if (held(GLFW_KEY_S)) camera.position -= camera.forward * step;
            if (held(GLFW_KEY_A)) camera.position -= camera.right() * step;
            if (held(GLFW_KEY_D)) camera.position += camera.right() * step;

            constexpr float margin = 0.2f;
            camera.position.x = std::clamp(
                camera.position.x, -halfWidth + margin, halfWidth - margin);
            camera.position.z = std::clamp(
                camera.position.z, -halfLength + margin, halfLength - margin);

            int width, height;
            glfwGetFramebufferSize(handle, &width, &height);
            if (width > 0 && height > 0) {
                const float aspect = static_cast<float>(width) / height;
                const glm::mat4 viewProjection =
                    camera.getProjectionMatrix(aspect) * camera.getViewMatrix();

                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
                glUniformMatrix4fv(matrixLocation, 1, GL_FALSE,
                                   glm::value_ptr(viewProjection));
                glDrawArrays(GL_TRIANGLES, 0, vertexCount);
            }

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