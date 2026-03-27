#pragma once

#include <cstdint>
#include <GLFW/glfw3.h>

#include <filament/Engine.h>
#include <filament/Renderer.h>
#include <filament/SwapChain.h>
#include <filament/View.h>
#include <filament/Scene.h>
#include <filament/Camera.h>
#include <filament/Skybox.h>
#include <filament/Viewport.h>
#include <utils/EntityManager.h>

class EngineRenderer
{
public:
    EngineRenderer() = default;
    ~EngineRenderer();

    void Initialize(GLFWwindow* window, void* nativeWindowHandle);
    void RenderFrame();
    void Shutdown();

private:
    GLFWwindow* mWindow = nullptr;
    void* mNativeWindowHandle = nullptr;

    filament::Engine* mEngine = nullptr;
    filament::Renderer* mRenderer = nullptr;
    filament::SwapChain* mSwapChain = nullptr;
    filament::View* mView = nullptr;
    filament::Scene* mScene = nullptr;
    filament::Camera* mCamera = nullptr;

    utils::Entity mCameraEntity;
    uint32_t mWidth = 1280;
    uint32_t mHeight = 720;
};