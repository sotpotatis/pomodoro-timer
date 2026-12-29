/*
 * software_constants.h
 * Includes software-related constants used throughout the project.
 */ 

#pragma once
// ===== Timer constants =====
// The clock selection to use for the timer, see bits CS[0:2] in TCR0B. Default is to use system clock but
// with a prescaler of system clock / 64, which is equivalent to a the CS0:2 bits in TCR0B being set to 011.
#define TIMER_PRESCALER_VALUE 0b011
// Defines how many times the timer needs to tick up before 1 (one) ms has been reached.
// This depends on your timer prescaler value and the clock frequency (see constants just above this)
#define TICKS_PER_MS 124
// Where to store the timer calibration value (in which EEPROM address). A low and a high bit is stored.
#define TIMER_CALIBRATION_EEPROM_ADDRESS_H  3
#define TIMER_CALIBRATION_EEPROM_ADDRESS_L  4
#define RUN_TIMER_CALIBRATION 0
#define RUN_TIMER_TEST 0
// ===== ADC Button press detection constants =====
// Button press detection is done via ADC, by sampling the ADC every n ms.
#define BUTTON_SAMPLE_RATE_MS 5 // The millisecond delay between each ADC sample. Must be >= 1ms due to how the code currently works
#define ADC_PRESCALER_VALUE 7 // The prescaler to use for the ADC. Defaults to 7 (1/128 prescaler)
// There are two different press types that can be detected:
// (1) TAPPED - A "quick" clickety click on the button.
// (2) HELD - When the user holds down the button
// The thresholds for these detections can be found below
// Button n is declared debounced after the ADC matched the buttons voltage level
// for DEBOUNCE_SAMPLE_LIMIT ADC samples.
#define DEBOUNCE_SAMPLE_LIMIT 13
// A button is declared held if it has been declared debounced = true for HOLD_SAMPLE_LIMIT number of
// ADC samples.
#define HOLD_SAMPLE_LIMIT 150
// A button is declared tapped if it has been declared debounced = true for **maximum** TAP_SAMPLE_LIMIT number of
// ADC samples.
#define TAP_SAMPLE_LIMIT 80
// ==== Charlieplexing Constants ====
#define LEDS_REFRESH_RATE_MS 1
// There are two kinds of LEDs:
// First kind is used to help a user understanding the current mode of the timer
// (e.g. what it is counting down - work time or break time?). I call these "mode indicator
// LEDs". They are labelled: WORK, BREAK and REPETITIONS and located in the top right corner
// of the PCB
//
// Second kind is those used to indicate a numeric value of some sort (e.g. the work time remaining).
// These are called "value indicator LEDs" and are LEDs that each have numbers beneath them (on the
// PCB). For example, such an LED might have "5MIN" underneath it.
//
// NOTE that the underlying implementation (see src/) needs to change if the sum of these
// two LED numbers increases(!)
#define NUMBER_OF_CHARLIEPLEXED_MODE_INDICATOR_LEDS 3
#define NUMBER_OF_CHARLIEPLEXED_VALUE_INDICATOR_LEDS 12
#define NUMBER_OF_CHARLIEPLEXED_LEDS (NUMBER_OF_CHARLIEPLEXED_MODE_INDICATOR_LEDS + NUMBER_OF_CHARLIEPLEXED_VALUE_INDICATOR_LEDS)
