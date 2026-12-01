#include <cstdlib>
#include <cmath>
#include <iostream>
#include <vector>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#define GLM_FORCE_RADIANS
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"


#include "../renderlib/renderlib.h"

#include "GLSL.h"

int CheckGLErrors(const char *s)
{
    int errCount = 0;
    return errCount;
}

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


int main(void)
{
    /* Initialize the library */
    if (!glfwInit()) {
        exit(-1);
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    /* Create a windowed mode window and its OpenGL context */
    int winWidth = 1000;
    float aspectRatio = 1.0;
    int winHeight = winWidth / aspectRatio;

    GLFWwindow* window = glfwCreateWindow(
        winWidth,
        winHeight,
        "GLFW Example",
        NULL,
        NULL
    );

    if (!window) {
        std::cerr << "GLFW did not create a window!" << std::endl;

        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;
    GLenum err = glewInit();

    if (err != GLEW_OK) {
        std::cerr << "GLEW Error! glewInit failed, exiting."
                  << std::endl;
        exit(EXIT_FAILURE);
    }

    const GLubyte* renderer = glGetString(GL_RENDERER);
    const GLubyte* version = glGetString(GL_VERSION);

    std::cout << "Renderer: " << renderer << std::endl;
    std::cout << "OpenGL version supported: " << version << std::endl;
    std::cout << "GLFW Version: " << glfwGetVersionString() << std::endl;

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glClearColor(0.2f, 0.25f, 0.3f, 1.0f);

    int fb_width, fb_height;

    glfwGetFramebufferSize(window, &fb_width, &fb_height);
    glViewport(0, 0, fb_width, fb_height);

    //Camera creation
    OpenGLCamera camera;


    GLint major_version;
    glGetIntegerv(GL_MAJOR_VERSION, &major_version);
    std::cout << "GL_MAJOR_VERSION: " << major_version << std::endl;


    // Create the triangle VBO
    GLuint m_triangleVBO[1];

    glGenBuffers(1, m_triangleVBO);
    glBindBuffer(GL_ARRAY_BUFFER, m_triangleVBO[0]);
    // Each object occupies a range of the shared VBO.
    struct DrawObject {
        GLint first;
        GLsizei count;
        glm::vec3 diffuse;
        bool blinnPhong;
    };
    std::vector<DrawObject> drawObjects;
    std::vector<float> host_VertexBuffer;

    auto addObject = [&](const Shape& shape, glm::vec3 diffuse,
                         bool blinnPhong = false) {
        auto vertices = shape.getOpenGLVertices(3);
        drawObjects.push_back({
            static_cast<GLint>(host_VertexBuffer.size() / 6),
            static_cast<GLsizei>(vertices.size() / 6),
            diffuse, blinnPhong
        });
        host_VertexBuffer.insert(host_VertexBuffer.end(),
                                 vertices.begin(), vertices.end());
    };

    Sphere bigSphere(point3(0, 1, -1), 1.0,
                     color(0.85, 0.15, 0.15), nullptr);
    Sphere smallSphere(point3(1.2, 0.4, 1), 0.4,
                       color(0.95, 0.85, 0.2), nullptr);
    Triangle ground1(point3(-4, 0, 3), point3(4, 0, 3),
                     point3(4, 0, -5), color(0.6, 0.6, 0.6), nullptr);
    Triangle ground2(point3(-4, 0, 3), point3(4, 0, -5),
                     point3(-4, 0, -5), color(0.6, 0.6, 0.6), nullptr);
    Triangle triThroughSphere(point3(-2.6, 0, -1), point3(-0.2, 0, -1),
                              point3(-1.4, 2.5, -1), color(0.2, 0.35, 0.9), nullptr);
    Triangle triStanding(point3(1.4, 0, 0.5), point3(2.8, 0, -0.5),
                         point3(2.4, 1.8, 0), color(0.25, 0.8, 0.3), nullptr);

    addObject(bigSphere, glm::vec3(0.85f, 0.15f, 0.15f), true);
    addObject(smallSphere, glm::vec3(0.95f, 0.85f, 0.2f));
    addObject(ground1, glm::vec3(0.6f));
    addObject(ground2, glm::vec3(0.6f));
    addObject(triThroughSphere, glm::vec3(0.2f, 0.35f, 0.9f));
    addObject(triStanding, glm::vec3(0.25f, 0.8f, 0.3f));

    int numBytes = host_VertexBuffer.size() * sizeof(float);

    glBufferData(
        GL_ARRAY_BUFFER,
        numBytes,
        host_VertexBuffer.data(),
        GL_STATIC_DRAW
    );

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    host_VertexBuffer.clear();


    // Create VAO
    GLuint m_VAO;

    glGenVertexArrays(1, &m_VAO);
    glBindVertexArray(m_VAO);

    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, m_triangleVBO[0]);

// Position
glVertexAttribPointer(
    0,
    3,
    GL_FLOAT,
    GL_FALSE,
    6 * sizeof(GLfloat),
    (void*)0
);

// Normal
glEnableVertexAttribArray(1);
glVertexAttribPointer(
    1,
    3,
    GL_FLOAT,
    GL_FALSE,
    6 * sizeof(GLfloat),
    (void*)(3 * sizeof(GLfloat))
);

    glBindVertexArray(0);


    double timeDiff = 0.0;
    double startFrameTime = 0.0;
    double endFrameTime = 0.0;
    float triangleRotation = 0.0f;


// Setup shaders
sivelab::GLSLObject shader;

shader.addShader(
    "./OpenGL/vertexShader_PrepForFragment.glsl",
    sivelab::GLSLObject::VERTEX_SHADER
);

shader.addShader(
    "vertexShader_Lambertian.glsl",
    sivelab::GLSLObject::FRAGMENT_SHADER
);

shader.createProgram();

    //Get all three matrix uniforms
    GLuint projMatrixID = shader.createUniform("projMatrix");
    GLuint viewMatrixID = shader.createUniform("viewMatrix");
    GLuint modelMatrixID = shader.createUniform("modelMatrix");
    GLint lightPosID1 = shader.createUniform("lightPos1");
    GLint lightPosID2 = shader.createUniform("lightPos2");
    GLint lightIntensityID1 = shader.createUniform("lightIntensity1");
    GLint lightIntensityID2 = shader.createUniform("lightIntensity2");
    GLint cameraPosID = shader.createUniform("cameraPos");
    GLint useBlinnPhongID = shader.createUniform("useBlinnPhong");

    GLint diffuseColorID = shader.createUniform("diffuseColor");
    GLint specularColorID = shader.createUniform("specularColor");
    GLint shininessID = shader.createUniform("shininess");



    glm::vec3 objectPosition(0.0f);


    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        endFrameTime = glfwGetTime();
        timeDiff = endFrameTime - startFrameTime;
        startFrameTime = glfwGetTime();


        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        //Get projection and view matrices from camera
        glfwGetFramebufferSize(window, &fb_width, &fb_height);

        if (fb_height == 0) {
            glfwPollEvents();
            continue;
        }

        glViewport(0, 0, fb_width, fb_height);

        float currentAspect =
            static_cast<float>(fb_width) / fb_height;

        glm::mat4 M_proj =
            camera.getProjectionMatrix(currentAspect);

        glm::mat4 M_view =
            camera.getViewMatrix();


        //Create an animated model matrix
        float elapsed = static_cast<float>(glfwGetTime());

        glm::mat4 M_model(1.0f);

        // Move triangle left and right
        M_model = glm::translate(M_model, objectPosition);
        // Rotate triangle around Y-axis
        if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS) {
            triangleRotation += static_cast<float>(timeDiff);
        }
        M_model = glm::rotate(
            M_model,
            triangleRotation,
            glm::vec3(0.0f, 1.0f, 0.0f)
        );

        // Scale triangle
        M_model = glm::scale(
            M_model,
            glm::vec3(1.0f)
        );
        //RENDER
        shader.activate();


        //Send all matrices to the GPU
        glUniformMatrix4fv(
            projMatrixID,
            1,
            GL_FALSE,
            glm::value_ptr(M_proj)
        );

        glUniformMatrix4fv(
            viewMatrixID,
            1,
            GL_FALSE,
            glm::value_ptr(M_view)
        );

        glUniformMatrix4fv(
            modelMatrixID,
            1,
            GL_FALSE,
            glm::value_ptr(M_model)
        );

        // Light position
        glUniform3f(lightPosID1, 5.0f, 8.0f, 6.0f);
        glUniform3f(lightPosID2, -6.0f,5.0f,2.0f);

        glUniform3f(lightIntensityID1, 1.0f, 1.0f, 1.0f);
        glUniform3f(lightIntensityID2, 0.4f, 0.4f, 0.4f);

        // Camera position
        glUniform3fv(
        cameraPosID,
        1,
        glm::value_ptr(camera.position)
        );

        glBindVertexArray(m_VAO);
        for (const auto& object : drawObjects) {
            glUniform3fv(diffuseColorID, 1, glm::value_ptr(object.diffuse));
            glUniform3f(specularColorID, 1.0f, 1.0f, 1.0f);
            glUniform1f(shininessID, 32.0f);
            glUniform1i(useBlinnPhongID, object.blinnPhong ? 1 : 0);
            glDrawArrays(GL_TRIANGLES, object.first, object.count);
        }
        glBindVertexArray(0);

        shader.deactivate();


        // Swap buffers
        glfwSwapBuffers(window);

        // Poll for events
        glfwPollEvents();

        // Camera movement
        float moveRatePerFrame = 0.05f;

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            camera.position += camera.forward * moveRatePerFrame;
        }
        else if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
            objectPosition.x -= moveRatePerFrame;
        }
        else if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            camera.position -= camera.forward * moveRatePerFrame;
        }
        else if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            objectPosition.x += moveRatePerFrame;
        }


        if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS) {
            if (timeDiff > 0.0) {
                std::cout << "fps: "
                          << 1.0 / timeDiff
                          << std::endl;
            }
        }

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, 1);
        }
    }

    glfwTerminate();
    return 0;
}
