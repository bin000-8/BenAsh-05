#include "../header/context.h"
#include <stdexcept>

plContext::plContext(int width, int height) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        throw std::runtime_error(SDL_GetError());
    }
    if (!SDL_CreateWindowAndRenderer(
        "smgl client",
        width,
        height,
        0,
        &window,
        &renderer
    )) {
        std::string error = SDL_GetError();
        SDL_Quit();
        throw std::runtime_error(error);
    }
}

void plContext::handle_events() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            end = true;
        }
    }
}

plContext::~plContext() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}