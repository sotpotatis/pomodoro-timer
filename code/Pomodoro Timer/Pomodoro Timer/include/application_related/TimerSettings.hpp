#pragma once
#include <stdint.h>

struct TimerSettings {
	public:
		uint8_t work_time_minutes = 60;
		uint8_t break_time_minutes = 15;
		uint8_t number_of_repetitions = 1;
};