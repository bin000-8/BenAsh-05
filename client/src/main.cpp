#include "../header/context.h"
#include "../header/frame_decoder.h"
#include "../header/display.h"

#include <SDL3/SDL_main.h>
#include <iostream>
#include <exception>

int main(int argc, char* argv[]) {
    plFrame_decoder PlFrame_decoder;
    PlFrame_decoder.open("stream.sdp");
    plContext PlContext(
        PlFrame_decoder.get_width(),
        PlFrame_decoder.get_height()
    );

    plDisplay PlDisplay(
        &PlContext,
        PlFrame_decoder.get_width(),
        PlFrame_decoder.get_height()
    );

    while (!PlContext.end) {
        PlContext.handle_events();
        if (PlContext.end) break;
        const AVFrame* frame = PlFrame_decoder.read_frame();
        if (!frame) break;
        PlDisplay.present_frame(frame);
    }
    return 0;
}