#include "../header/context.h"
#include "../header/frame_decoder.h"
#include "../header/display.h"
#include "../header/input_sender.h"
#include <input_prot.h>
#include <boost/asio.hpp>
#include <boost/version.hpp>

#include <SDL3/SDL_main.h>
#include <iostream>
#include <exception>

int main(int argc, char* argv[]) {
    boost::asio::io_context io_context;
    boost::asio::ip::udp::socket socket(
        io_context,
        boost::asio::ip::udp::v4()
    );
    std::cout << "Boost version: "
              << BOOST_LIB_VERSION << std::endl;
    std::cout << "UDP socket created successfully!"
              << std::endl;
    plFrame_decoder PlFrame_decoder;
    PlFrame_decoder.open("stream.sdp");
    plContext PlContext(
        PlFrame_decoder.get_width(),
        PlFrame_decoder.get_height()
    );
    SDL_SetWindowRelativeMouseMode(PlContext.window, true);
    plDisplay PlDisplay(
        &PlContext,
        PlFrame_decoder.get_width(),
        PlFrame_decoder.get_height()
    );
    plInput_sender PlInput_sender("127.0.0.1", 5002);
    while (!PlContext.end) {
        PlContext.handle_events();
        if (PlContext.end) break;
        const bool* keyboard = SDL_GetKeyboardState(nullptr);
        std::uint8_t keys = 0;
        float mouse_dx = 0.0f;
        float mouse_dy = 0.0f;
        SDL_GetRelativeMouseState(&mouse_dx, &mouse_dy);
        if (SDL_GetWindowFlags(PlContext.window) & SDL_WINDOW_INPUT_FOCUS) {
            if (keyboard[SDL_SCANCODE_W]) keys |= input::W;
            if (keyboard[SDL_SCANCODE_A]) keys |= input::A;
            if (keyboard[SDL_SCANCODE_S]) keys |= input::S;
            if (keyboard[SDL_SCANCODE_D]) keys |= input::D;
            if (keyboard[SDL_SCANCODE_ESCAPE]) {
                PlContext.end = true;
                break;
            }
        }
        else {
            mouse_dx = 0.0f;
            mouse_dy = 0.0f;
        }

                                                    if (mouse_dx != 0.0f || mouse_dy != 0.0f) {
                                                std::cout << "CLIENT Mouse: "
                                                          << mouse_dx << ", "
                                                          << mouse_dy << std::endl;
                                            }



        PlInput_sender.send_input(keys, mouse_dx, mouse_dy);
        const AVFrame* frame = PlFrame_decoder.read_frame();
        if (!frame) break;
        PlDisplay.present_frame(frame);
    }
    return 0;
}