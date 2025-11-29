#include <iostream>
#include <SDL3/SDL.h>

int main() {
    // 1. Initialize Video
    // SDL3 returns true (1) on success, unlike SDL2 which returned 0.
    if (SDL_Init(SDL_INIT_VIDEO) == false) {
        std::cerr << "SDL failed to start: " << SDL_GetError() << std::endl;
        return 1;
    }

    // 2. Create Window
    // SDL3 Simplification: We don't need to specify X and Y position anymore.
    // Syntax: Title, Width, Height, Flags
    SDL_Window* window = SDL_CreateWindow("My Lua Engine", 800, 600, SDL_WINDOW_RESIZABLE);

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    if (window == nullptr) {
        std::cerr << "Window failed to create: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    // 3. The Game Loop
    // This keeps the window open until you click X
    bool isRunning = true;
    while (isRunning) {
        SDL_Event event;
        // Check for events (keyboard, mouse, window close)
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                isRunning = false;
            }
        }
        SDL_SetRenderDrawColor(renderer, 100, 0, 200, 255);
        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);
    }

    // 4. Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}