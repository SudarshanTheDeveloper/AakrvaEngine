#define NOMINMAX
#define GLFW_EXPOSE_NATIVE_WIN32

#include <iostream>
#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

#include "../Renderer/Renderer.h"

int main()
{
    if (!glfwInit())
    {
        std::cout << "Failed to initialize GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Aakarva Engine", nullptr, nullptr);
    if (!window)
    {
        std::cout << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    void* nativeHandle = (void*)glfwGetWin32Window(window);

    EngineRenderer renderer;
    renderer.Initialize(window, nativeHandle);

    while (!glfwWindowShouldClose(window))
    {
        renderer.RenderFrame();
        glfwPollEvents();
    }

    renderer.Shutdown();

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}