#include "input_prot.h"
#include "../header/input_sender.h"
#include <array>
#include <cstring>

plInput_sender::plInput_sender(const std::string& address, std::uint16_t port)
    : socket(io_context, boost::asio::ip::udp::v4()),
      server_endpoint(
          boost::asio::ip::make_address(address),
          port
      ) {
}

void plInput_sender::send_input(std::uint8_t keys, float mouse_dx, float mouse_dy) {
        std::array<std::uint8_t, input::PACKET_SIZE> packet{};
        packet[0] = keys;
        std::memcpy(packet.data() + 1, &mouse_dx, sizeof(float));
        std::memcpy(packet.data() + 5, &mouse_dy, sizeof(float));
        socket.send_to(
            boost::asio::buffer(packet),
            server_endpoint
        );
    }