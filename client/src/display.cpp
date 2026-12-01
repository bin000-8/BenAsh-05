#include "../header/display.h"
#include <stdexcept>

plDisplay::plDisplay(
    plContext* context,
    int width,
    int height
) {
    this->context = context;
    this->width = width;
    this->height = height;

    texture = SDL_CreateTexture(
        context->renderer,
        SDL_PIXELFORMAT_IYUV,
        SDL_TEXTUREACCESS_STREAMING,
        width,
        height
    );

    if (!texture) {
        throw std::runtime_error(SDL_GetError());
    }
}

void plDisplay::present_frame(const AVFrame* frame) {
    if (!frame ||
        frame->format != AV_PIX_FMT_YUV420P ||
        frame->width != width ||
        frame->height != height) {

        throw std::runtime_error(
            "Unexpected video frame format"
        );
    }

    if (!SDL_UpdateYUVTexture(
        texture,
        nullptr,
        frame->data[0],
        frame->linesize[0],
        frame->data[1],
        frame->linesize[1],
        frame->data[2],
        frame->linesize[2]
    )) {
        throw std::runtime_error(SDL_GetError());
    }

    if (!SDL_RenderClear(context->renderer) ||
        !SDL_RenderTexture(
            context->renderer,
            texture,
            nullptr,
            nullptr
        ) ||
        !SDL_RenderPresent(context->renderer)) {

        throw std::runtime_error(SDL_GetError());
    }
}

plDisplay::~plDisplay() {
    SDL_DestroyTexture(texture);
}