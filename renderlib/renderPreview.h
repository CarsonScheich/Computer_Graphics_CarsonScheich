#pragma once

#include <functional>


class Framebuffer;
class color;

void showRenderPreview(
    Framebuffer& framebuffer,
    const std::function<color(int x, int y)>& renderPixel);