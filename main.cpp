#include <iostream>
#include <SDL3/SDL.h>
#include <sol/sol.hpp>

int main() {
    sol::state lua;
    lua.open_libraries(sol::lib::base);

    try {
        lua.script("print('Hello World!')");
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    // 1. Init SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL Init Failed: " << SDL_GetError() << std::endl;
        return 1;
    }

    // 2. Create Window
    SDL_Window* window = SDL_CreateWindow("My 3D Engine", 800, 600, SDL_WINDOW_RESIZABLE);
    if (!window) {
        std::cerr << "Window Failed: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    // ==========================================
    // 3. THE SAFE GPU SETUP
    // ==========================================

    // FIX 1: Allow ANY shader format.
    // This lets Windows use DirectX (DXIL) and Raspberry Pi use Vulkan (SPIRV).
    // It prevents crashing on machines that don't have Vulkan installed.
    SDL_GPUShaderFormat shader_formats =
        SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL;

    // Disable debug layer for now to stop the crash
    SDL_GPUDevice* gpu = SDL_CreateGPUDevice(shader_formats, false, NULL);

    if (gpu == nullptr) {
        std::cerr << "GPU Create Failed: " << SDL_GetError() << std::endl;
        return 1;
    }

    // Claim Window
    if (!SDL_ClaimWindowForGPUDevice(gpu, window)) {
        std::cerr << "GPU Claim Failed: " << SDL_GetError() << std::endl;
        return 1;
    }

    // ==========================================
    // 4. The Loop
    // ==========================================
    bool isRunning = true;
    while (isRunning) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) isRunning = false;
        }

        // 1. Get Command Buffer
        SDL_GPUCommandBuffer* cmd = SDL_AcquireGPUCommandBuffer(gpu);
        if (cmd == nullptr) {
            // GPU is busy or failed. Retry next frame.
            continue;
        }

        // 2. Get Swapchain Texture
        SDL_GPUTexture* swapchainTexture;
        if (!SDL_AcquireGPUSwapchainTexture(cmd, window, &swapchainTexture, NULL, NULL)) {
            // Failed to acquire. Cancel and retry.
            SDL_CancelGPUCommandBuffer(cmd);
            continue;
        }

        // --- NEW SAFETY CHECK ---
        // Sometimes Acquire returns true, but gives a NULL texture (e.g., window minimized).
        if (swapchainTexture == nullptr) {
            SDL_CancelGPUCommandBuffer(cmd);
            continue;
        }
        // ------------------------

        // 3. Setup Color Target
        SDL_GPUColorTargetInfo color_target_info = {};
        color_target_info.texture = swapchainTexture;
        color_target_info.clear_color = { 0.0f, 1.0f, 0.0f, 1.0f };
        color_target_info.load_op = SDL_GPU_LOADOP_CLEAR;
        color_target_info.store_op = SDL_GPU_STOREOP_STORE;

        // 4. Begin Pass (The Crash Site)
        SDL_GPURenderPass* render_pass = SDL_BeginGPURenderPass(cmd, &color_target_info, 1, NULL);

        // Final Safety Check: Did the pass actually start?
        if (render_pass != nullptr) {
            SDL_EndGPURenderPass(render_pass);
        }

        SDL_SubmitGPUCommandBuffer(cmd);
    }

    // Cleanup
    SDL_ReleaseWindowFromGPUDevice(gpu, window);
    SDL_DestroyGPUDevice(gpu);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}