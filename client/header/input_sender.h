#ifndef INPUT_SENDER_H
#define INPUT_SENDER_H

#include <boost/asio.hpp>
#include <cstdint>
#include <string>

struct plInput_sender {
    plInput_sender(
        const std::string& address,
        std::uint16_t port
    );

    void send_input(std::uint8_t keys, float mouse_dx, float mouse_dy);
    boost::asio::io_context io_context;
    boost::asio::ip::udp::socket socket;
    boost::asio::ip::udp::endpoint server_endpoint;
};
#endif