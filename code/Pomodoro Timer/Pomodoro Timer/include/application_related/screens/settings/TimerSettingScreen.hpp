/* TimerSettingScreen.hpp
A class that can be used for any screen that is supposed to change a setting,
where the setting is an integer value stored in memory somewhere. The user changes
the value by short-pressing buttons, mapped to "increment" or "decrement" respectively.
LEDs light up as explained in SettingValueIndicator to indicate which setting a user has set.
*/

#include "./SettingValueIndicator.hpp"
#include "../../../hardware_related/buttons/ButtonReader.hpp"
#include "../../ScreenSwitcher.hpp"

#include <stdint.h>

struct TimerSettingScreen : Screen, ButtonEventHandler {
	public:
		TimerSettingScreen(LEDController& led_controller, ButtonReader& button_reader, ScreenSwitcher& screen_switcher, LED related_mode_led, uint8_t& related_setting_field, const uint8_t (&valid_setting_values)[NUMBER_OF_CHARLIEPLEXED_VALUE_INDICATOR_LEDS]);
		void on_transition_to() override;
		void notify_about_button_press(Button pressed_button, Duration pressing_duration) override;
		void set_previous_screen(Screen* previous_screen);
		void set_next_screen(Screen* previous_screen);
		void set_previous_and_next_screen(Screen* previous_screen, Screen* next_screen);
		
	private:
		LEDController& led_controller;
		ButtonReader& button_reader;
		ScreenSwitcher& screen_switcher;
		Screen* previous_screen;
		Screen* next_screen;
		LED related_mode_led;
		uint8_t& related_setting_field;
		SettingValueIndicator setting_value_indicator;
		void set_leds_to_show_related_mode();
		void on_long_button_press(const Button pressed_button);
		void on_short_button_press(const Button pressed_button);
		
		static const Button INCREMENT_BUTTON = RIGHT_BUTTON;
		static const Button DECREMENT_BUTTON = LEFT_BUTTON;
		static const Button NEXT_SCREEN_BUTTON = RIGHT_BUTTON;
		static const Button PREVIOUS_SCREEN_BUTTON = LEFT_BUTTON;
};