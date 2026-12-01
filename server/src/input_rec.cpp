#include "../header/input_rec.h"
#include "input_prot.h"
#include <array>
#include <cstring>
#include <cmath>
#include <chrono>

plInput_receiver::plInput_receiver(std::uint16_t port)
    : socket(
        io_context,
        boost::asio::ip::udp::endpoint(
            boost::asio::ip::make_address("127.0.0.1"),
            port
        )
    ) {
    socket.non_blocking(true);
}

void plInput_receiver::receive_input() {
    mouse_dx = 0.0f;
    mouse_dy = 0.0f;
    for (int i = 0; i < 64; i++) {
        std::array<std::uint8_t, 256> buffer{};
        boost::asio::ip::udp::endpoint sender_endpoint;
        boost::system::error_code ec;
        std::size_t received = socket.receive_from(
                boost::asio::buffer(buffer),
                sender_endpoint,
                0,
                ec
            );
        if (ec == boost::asio::error::would_block ||
            ec == boost::asio::error::try_again) {
            break;
        }
        if (ec) break;
        if (received != input::PACKET_SIZE) continue;
        float dx = 0.0f;
        float dy = 0.0f;
        std::memcpy(&dx, buffer.data() + 1, sizeof(float));
        std::memcpy(&dy, buffer.data() + 5, sizeof(float));
        if (!std::isfinite(dx) || !std::isfinite(dy)) {
            continue;
        }
        keys = buffer[0] & 0x0F;
        mouse_dx += dx;
        mouse_dy += dy;
        last_received = std::chrono::steady_clock::now();
    }

    if (std::chrono::steady_clock::now() - last_received >
        std::chrono::milliseconds(250)) {
        keys = 0;
    }
}

std::uint8_t plInput_receiver::get_keys() const {
    return keys;
}

float plInput_receiver::get_mouse_dx() const {
    return mouse_dx;
}

float plInput_receiver::get_mouse_dy() const {
    return mouse_dy;
}