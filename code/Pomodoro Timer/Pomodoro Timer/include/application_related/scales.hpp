#pragma once
#include <stdint.h>
#include "../software_constants.h"
// On the PCB, there are currently two different "scales":
// - one showing different time values: 1M, 3M, ..., 90M.
// - another showing the numbers 1, 2, ..., 12.
// These scales are used to indicate three different things: work time, break time,
// and number of repetitions. The values as set on the silkscreen is below.
const uint8_t WORK_AND_BREAK_TIME_SCALE[NUMBER_OF_CHARLIEPLEXED_VALUE_INDICATOR_LEDS] = {1, 3, 5, 10, 15, 20, 25, 30, 45, 60, 75, 90};
const uint8_t NUMBER_OF_REPETITIONS_SCALE[NUMBER_OF_CHARLIEPLEXED_VALUE_INDICATOR_LEDS] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};