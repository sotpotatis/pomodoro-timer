// Contains a list of all LEDs on the device. The corresponding value is an
// "index" of the LED, defined in the same way as done by the charlieplexing.h
// library.
#pragma once
enum LED {
	SCALE_LED_1 = 0,
	SCALE_LED_2 = 1,
	SCALE_LED_3 = 2,
	SCALE_LED_4 = 3,
	SCALE_LED_5 = 4,
	SCALE_LED_6 = 5,
	SCALE_LED_7 = 6,
	SCALE_LED_8 = 7,
	SCALE_LED_9 = 8,
	SCALE_LED_10 = 9,
	SCALE_LED_11 = 10,
	SCALE_LED_12 = 11,
	WORK_LED = 12,
	BREAK_LED = 13,
	REPETITIONS_LED = 14
};