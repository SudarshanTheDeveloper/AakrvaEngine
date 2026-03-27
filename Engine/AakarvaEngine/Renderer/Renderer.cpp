#define NOMINMAX

#include "Renderer.h"
#include <iostream>

using namespace filament;
using namespace filament::math;

EngineRenderer::~EngineRenderer()
{
    Shutdown();
}

void EngineRenderer::Initialize(GLFWwindow* window, void* nativeWindowHandle)
{
    mWindow = window;
    mNativeWindowHandle = nativeWindowHandle;

    std::cout << "Initializing Filament Engine...\n";

    mEngine = Engine::create();
    if (!mEngine)
    {
        std::cout << "Failed to create Filament Engine\n";
        return;
    }

    mRenderer = mEngine->createRenderer();
    if (!mRenderer)
    {
        std::cout << "Failed to create Filament Renderer\n";
        return;
    }

    mSwapChain = mEngine->createSwapChain(mNativeWindowHandle);
    if (!mSwapChain)
    {
        std::cout << "Failed to create SwapChain\n";
        return;
    }

    mView = mEngine->createView();
    mScene = mEngine->createScene();

    mCameraEntity = utils::EntityManager::get().create();
    mCamera = mEngine->createCamera(mCameraEntity);

    int width = 0, height = 0;
    glfwGetFramebufferSize(mWindow, &width, &height);
    if (width <= 0) width = 1280;
    if (height <= 0) height = 720;

    mWidth = static_cast<uint32_t>(width);
    mHeight = static_cast<uint32_t>(height);

    mCamera->setProjection(
        45.0,
        (double)mWidth / (double)mHeight,
        0.1,
        100.0,
        Camera::Fov::VERTICAL
    );

    mCamera->lookAt(
        float3{ 0.0f, 0.0f, 3.0f },
        float3{ 0.0f, 0.0f, 0.0f },
        float3{ 0.0f, 1.0f, 0.0f }
    );

    mView->setScene(mScene);
    mView->setCamera(mCamera);

    filament::Viewport viewport;
    viewport.left = 0;
    viewport.bottom = 0;
    viewport.width = mWidth;
    viewport.height = mHeight;
    mView->setViewport(viewport);

    Renderer::ClearOptions options;
    options.clear = true;
    options.clearColor = { 0.1f, 0.2f, 0.4f, 1.0f };
    mRenderer->setClearOptions(options);

    auto skybox = filament::Skybox::Builder()
        .color({ 0.1f, 0.2f, 0.4f, 1.0f })
        .build(*mEngine);
    mScene->setSkybox(skybox);

    std::cout << "Filament Renderer Initialized!\n";
}

void EngineRenderer::RenderFrame()
{
    if (!mEngine || !mRenderer || !mSwapChain || !mView)
        return;

    int width = 0, height = 0;
    glfwGetFramebufferSize(mWindow, &width, &height);

    if (width > 0 && height > 0)
    {
        uint32_t w = static_cast<uint32_t>(width);
        uint32_t h = static_cast<uint32_t>(height);

        if (w != mWidth || h != mHeight)
        {
            mWidth = w;
            mHeight = h;

            filament::Viewport viewport;
            viewport.left = 0;
            viewport.bottom = 0;
            viewport.width = mWidth;
            viewport.height = mHeight;
            mView->setViewport(viewport);

            mCamera->setProjection(
                45.0,
                (double)mWidth / (double)mHeight,
                0.1,
                100.0,
                Camera::Fov::VERTICAL
            );
        }
    }

    if (mRenderer->beginFrame(mSwapChain))
    {
        mRenderer->render(mView);
        mRenderer->endFrame();
    }
}

void EngineRenderer::Shutdown()
{
    if (!mEngine)
        return;

    if (mCameraEntity)
    {
        mEngine->destroy(mCameraEntity);
        mCameraEntity = {};
    }

    Engine::destroy(&mEngine);

    mRenderer = nullptr;
    mSwapChain = nullptr;
    mView = nullptr;
    mScene = nullptr;
    mCamera = nullptr;
    mNativeWindowHandle = nullptr;
}