#ifndef INPUT_H
#define INPUT_H
#include "../header/context.h"
#include <cstdint>

struct plInput {
	plContext* context;

	plInput(plContext* context);
	void handle_input(std::uint8_t remote_keys = 0, float remote_mouse_dx = 0.0f, float remote_mouse_dy = 0.0f);
};
#endif