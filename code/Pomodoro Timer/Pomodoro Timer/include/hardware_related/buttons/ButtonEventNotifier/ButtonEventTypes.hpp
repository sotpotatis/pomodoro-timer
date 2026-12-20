#include <stdint.h>
#pragma once

enum Button {
	LEFT_BUTTON = 0,
	PRESET_BUTTON_1 = 1,
	PRESET_BUTTON_2 = 2,
	PRESET_BUTTON_3 = 3,
	RIGHT_BUTTON = 4
};

const uint8_t NUMBER_OF_BUTTONS = 5;

enum Duration {
	SHORT_PRESS = 0,
	LONG_PRESS = 1
};

const uint8_t NUMBER_OF_DURATIONS = 2;



