#pragma once

struct GLFWwindow;

class GLWindow
{
    public:
    GLWindow(int width, int height, const char* title);
    ~GLWindow();

    GLWindow(const GLWindow&) = delete;
    GLWindow& operator=(const GLWindow&) = delete;

    bool shouldClose() const;
    void present();

    private:
    GLFWwindow* window_;
};
