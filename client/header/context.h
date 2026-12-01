#ifndef CONTEXT_H
#define CONTEXT_H

#include <SDL3/SDL.h>

struct plContext {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    bool end = false;

    plContext(int width, int height);
    ~plContext();
    void handle_events();
};

#endif