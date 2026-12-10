#include "renderPreview.h"
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "Framebuffer.h"
#include "color.h"

#include "../OpenGL/GLWindow.h"

#include <atomic>
#include <thread>
#include <vector>


void showRenderPreview(
    Framebuffer& fb,
    const std::function<color(int x, int y)>& renderPixel){
        const int width = fb.getfbWidth();
    const int height = fb.getfbHeight();
    constexpr int samplesPerAxis = 10;
    constexpr int maxDepth = 5;

    GLWindow window(width, height, "Ray Tracer Preview");
    GLFWwindow* handle = glfwGetCurrentContext();
    glfwSwapInterval(1);

    std::vector<unsigned char> pixels(
        static_cast<std::size_t>(width) * height * 3, 0);
       std::vector<std::atomic<bool>> rowReady(height);
        for (auto& ready : rowReady) {
            ready.store(false, std::memory_order_relaxed);
        }

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, width, height, 0,
                 GL_RGB, GL_UNSIGNED_BYTE, pixels.data());

    // Attach the texture to an OpenGL framebuffer so we can copy it
    // directly to the window with glBlitFramebuffer.
    GLuint previewFbo;
    glGenFramebuffers(1, &previewFbo);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, previewFbo);
    glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                          GL_TEXTURE_2D, texture, 0);
    glReadBuffer(GL_COLOR_ATTACHMENT0);

    std::thread renderWorker([&] {
        #pragma omp parallel for schedule(dynamic, 1)
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
            const color pixel = color::clamp_color(renderPixel(x, y));
            fb.setPixel(x, y, pixel);

            const std::size_t i =
                (static_cast<std::size_t>(y) * width + x) * 3;
            pixels[i]     = static_cast<unsigned char>(pixel.x() * 255.999);
            pixels[i + 1] = static_cast<unsigned char>(pixel.y() * 255.999);
            pixels[i + 2] = static_cast<unsigned char>(pixel.z() * 255.999);
        }

        // Publish the row only after all its pixels have been written.
            rowReady[y].store(true, std::memory_order_release);
    }
});

while (!window.shouldClose()) {
    for (int y = 0; y < height; ++y) {
        if (rowReady[y].exchange(false, std::memory_order_acquire)) {
            const std::size_t offset = static_cast<std::size_t>(y) * width * 3;
            glTexSubImage2D(GL_TEXTURE_2D, 0, 0, y, width, 1,
                            GL_RGB, GL_UNSIGNED_BYTE, pixels.data() + offset);
        }
    }
    int windowWidth, windowHeight;
    glfwGetFramebufferSize(handle, &windowWidth, &windowHeight);
    if (windowWidth > 0 && windowHeight > 0) {
        // Flip vertically because row 0 of your ray tracer is the top row.
        glBlitFramebuffer(0, 0, width, height,
                          0, windowHeight, windowWidth, 0,
                          GL_COLOR_BUFFER_BIT, GL_NEAREST);
    }

        window.present();
    }

    renderWorker.join();
    glDeleteFramebuffers(1, &previewFbo);
    glDeleteTextures(1, &texture);

    };