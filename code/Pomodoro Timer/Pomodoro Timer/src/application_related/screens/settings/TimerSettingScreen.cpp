#include "./../../../../include/application_related/screens/settings/TimerSettingScreen.hpp"


TimerSettingScreen::TimerSettingScreen(LEDController& led_controller, ButtonReader& button_reader, ScreenSwitcher& screen_switcher, LED related_mode_led, uint8_t& related_setting_field, const uint8_t (&valid_setting_values)[NUMBER_OF_CHARLIEPLEXED_VALUE_INDICATOR_LEDS])
: led_controller(led_controller)
, button_reader(button_reader)
, screen_switcher(screen_switcher)
, previous_screen(nullptr)
, next_screen(nullptr)
, related_mode_led(related_mode_led)
, related_setting_field(related_setting_field)
, setting_value_indicator(led_controller, valid_setting_values)
{};


void TimerSettingScreen::set_previous_screen(Screen* previous_screen){
	this->previous_screen = previous_screen;
}

void TimerSettingScreen::set_next_screen(Screen* next_screen){
	this->next_screen = next_screen;
}

void TimerSettingScreen::set_previous_and_next_screen(Screen* previous_screen, Screen* next_screen){
	this->set_previous_screen(previous_screen);
	this->set_next_screen(next_screen);
}

	
void TimerSettingScreen::set_leds_to_show_related_mode(){
	for (int i = WORK_LED; i <= REPETITIONS_LED; i++){
		LED led_to_set = static_cast<LED>(i);
		PowerState state_to_set = led_to_set == related_mode_led ? ON : OFF;
		this->led_controller.set_led(led_to_set, state_to_set);
	}
}

void TimerSettingScreen::on_transition_to(){
	this->set_leds_to_show_related_mode();
	this->setting_value_indicator.set_current_setting_value(related_setting_field);
	uint8_t buttons_to_subscribe_to_mask = (1 << NEXT_SCREEN_BUTTON) | (1 << PREVIOUS_SCREEN_BUTTON) | (1 << INCREMENT_BUTTON) | (1 << DECREMENT_BUTTON);
	uint8_t durations_to_subscribe_to_mask = (1 << LONG_PRESS) | (1 << SHORT_PRESS);
	this->button_reader.button_event_notifier.subscribe_to_button_press_events(*this, buttons_to_subscribe_to_mask, durations_to_subscribe_to_mask);
}

void TimerSettingScreen::on_short_button_press(const Button pressed_button){
	if (pressed_button == INCREMENT_BUTTON){
		this->setting_value_indicator.change_to_next_setting_value();
	}
	else if (pressed_button == DECREMENT_BUTTON) {
		this->setting_value_indicator.change_to_previous_setting_value();
	}	
}

void TimerSettingScreen::on_long_button_press(const Button pressed_button){
	Screen* screen_to_switch_to = nullptr;
	if (pressed_button == NEXT_SCREEN_BUTTON){
		screen_to_switch_to = this->next_screen;
	}
	else if (pressed_button == PREVIOUS_SCREEN_BUTTON){
		screen_to_switch_to = this->previous_screen;
	}
	
	if (screen_to_switch_to != nullptr){
		this->related_setting_field = this->setting_value_indicator.get_current_setting_value();
		this->screen_switcher.switch_screen(*screen_to_switch_to);
	}
}

void TimerSettingScreen::notify_about_button_press(const Button pressed_button, const Duration pressing_duration){
	if (pressing_duration == SHORT_PRESS){
		this->on_short_button_press(pressed_button);
	} else if (pressing_duration == LONG_PRESS) {
		this->on_long_button_press(pressed_button);
	};
};

	
