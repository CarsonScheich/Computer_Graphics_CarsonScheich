#include "GLWindow.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <stdexcept>

GLWindow::GLWindow(int width, int height, const char* title){
    if(!glfwInit()){
        throw std::runtime_error("Could not initialize GLFW. You messed up idoit");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

    window_ = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!window_){
        glfwTerminate();
        throw std::runtime_error("Could not create an OpenGL window. Better luck next time.");
    }

    glfwMakeContextCurrent(window_);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK){
        glfwDestroyWindow(window_);
        glfwTerminate();
        throw std::runtime_error("Could not initialize GLEW. You keep doing this man");
    }

    glfwSetFramebufferSizeCallback(window_, [](GLFWwindow*, int w, int h) {
        glViewport(0,0,w,h);
    });

    int framebufferWidth , framdebufferHeight;
    glfwGetFramebufferSize(window_, &framebufferWidth, &framdebufferHeight);
    glViewport(0,0, framebufferWidth, framdebufferHeight);
}

GLWindow::~GLWindow(){
    glfwDestroyWindow(window_);
    glfwTerminate();
}

bool GLWindow::shouldClose() const{
    return glfwWindowShouldClose(window_);
}


void GLWindow::present(){
    glfwSwapBuffers(window_);
    glfwPollEvents();
}
