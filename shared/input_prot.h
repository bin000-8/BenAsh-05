#ifndef INPUT_PROTOCOL_H
#define INPUT_PROTOCOL_H
#include <cstdint>
#include <cstddef>

namespace input {
    constexpr std::uint8_t W = 1 << 0;
    constexpr std::uint8_t A = 1 << 1;
    constexpr std::uint8_t S = 1 << 2;
    constexpr std::uint8_t D = 1 << 3;

    constexpr std::size_t PACKET_SIZE = 9;
}
#endif