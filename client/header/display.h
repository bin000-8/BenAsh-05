#ifndef DISPLAY_H
#define DISPLAY_H

#include <SDL3/SDL.h>
#include "../header/context.h"

extern "C" {
    #include <libavutil/frame.h>
}

struct plDisplay {
    plDisplay(plContext* context, int width, int height);
    ~plDisplay();

    void present_frame(const AVFrame* frame);
    plDisplay(const plDisplay&) = delete;
    plDisplay& operator=(const plDisplay&) = delete;

    plContext* context = nullptr;
    SDL_Texture* texture = nullptr;

    int width;
    int height;
};
#endif