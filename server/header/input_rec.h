#ifndef INPUT_REC_H
#define INPUT_REC_H

#include <boost/asio.hpp>
#include <cstdint>
#include <chrono>

struct plInput_receiver {
    plInput_receiver(std::uint16_t port);
    std::uint8_t keys = 0;
    float mouse_dx = 0.0f;
    float mouse_dy = 0.0f;
    std::chrono::steady_clock::time_point last_received = std::chrono::steady_clock::now();
    boost::asio::io_context io_context;
    boost::asio::ip::udp::socket socket;
    boost::asio::ip::udp::endpoint client_endpoint;

    void receive_input();
    std::uint8_t get_keys() const;
    float get_mouse_dx() const;
    float get_mouse_dy() const;
};

#endif