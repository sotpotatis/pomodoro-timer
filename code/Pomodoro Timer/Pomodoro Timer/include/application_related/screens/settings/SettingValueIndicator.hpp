/* SettingValueIndicator.hpp
A helper class intended to be used in settings screens, where you set a variable to a numeric value.
You give this class a list of values your setting can take, for example, [1, 2, ..., 12].
The class then provides utilities mainly to:
- change to the next/previous setting value in the list
- display the currently set value (as a "progress bar" from 1 to NUMBER_OF_CHARLIEPLEXED_VALUE_INDICATOR_LEDS.
Below is an example, say that setting value number 3 is chosen (out of NUMBER_OF_CHARLIEPLEXED_VALUE_INDICATOR_LEDS ones),
then the LEDs would show:
(ON)(ON)(ON)(OFF)(OFF)(OFF)(OFF)(OFF)(OFF)(OFF)(OFF)(OFF)
)

For example usage see TimerSettingScreen.
*/
#pragma once
#include "../../Screen.hpp"
#include "../../../hardware_related/leds/charlieplexing.h"
#include "../../../hardware_related/leds/LEDController.hpp"

#include "../../ValueChange.hpp"
#include <stdint.h>

struct SettingValueIndicator {
	public:
		void update_display_to_show_current_setting_value();
		uint8_t get_current_setting_value();
		void set_current_setting_value(uint8_t new_value);
		void change_to_previous_setting_value();
		void change_to_next_setting_value();

		SettingValueIndicator(LEDController& led_controller, const uint8_t (&selectable_setting_values)[NUMBER_OF_CHARLIEPLEXED_VALUE_INDICATOR_LEDS]);

	private:		
		LEDController& led_controller;
				
		uint8_t current_setting_value_index;
		uint8_t current_setting_value;
		
		uint8_t possible_setting_values[NUMBER_OF_CHARLIEPLEXED_VALUE_INDICATOR_LEDS];
		void change_setting_value_by_one_step(ValueChange value_change);
};