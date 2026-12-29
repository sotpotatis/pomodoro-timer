#include "./../../../../include/application_related/screens/settings/SettingValueIndicator.hpp"
#include "./../../../../include/application_related/array_search_utilities.hpp"

SettingValueIndicator::SettingValueIndicator(LEDController& led_controller, const uint8_t (&selectable_setting_values)[NUMBER_OF_CHARLIEPLEXED_VALUE_INDICATOR_LEDS])
: led_controller(led_controller)
, current_setting_value_index(0)
, current_setting_value(0)
, possible_setting_values()
{
	for (int i = 0; i < NUMBER_OF_CHARLIEPLEXED_VALUE_INDICATOR_LEDS; i++){
		possible_setting_values[i] = selectable_setting_values[i];
	}
}

uint8_t SettingValueIndicator::get_current_setting_value(){
	return current_setting_value;
};

void SettingValueIndicator::set_current_setting_value(uint8_t new_value){
	this->current_setting_value = new_value;
	this->current_setting_value_index = find_first_index_greater_than_or_equal_to(new_value, this->possible_setting_values, NUMBER_OF_CHARLIEPLEXED_VALUE_INDICATOR_LEDS);
	this->update_display_to_show_current_setting_value();
};

	
void SettingValueIndicator::update_display_to_show_current_setting_value(){
	for (int i = SCALE_LED_1; i <= SCALE_LED_12; i++){
		this->led_controller.set_led(static_cast<LED>(i), i <= this->current_setting_value_index ? ON: OFF);
	}
}

void SettingValueIndicator::change_to_previous_setting_value(){
	this->change_setting_value_by_one_step(DECREMENT);	
};

void SettingValueIndicator::change_to_next_setting_value(){
	this->change_setting_value_by_one_step(INCREMENT);
};

void SettingValueIndicator::change_setting_value_by_one_step(const ValueChange value_change){
	if (value_change == INCREMENT){
		this->current_setting_value_index = (this->current_setting_value_index+1) % NUMBER_OF_CHARLIEPLEXED_VALUE_INDICATOR_LEDS;	
	}
	else if (value_change == DECREMENT) {
		if (this->current_setting_value_index > 0) {
			this->current_setting_value_index--;
		}
		else {
			this->current_setting_value_index = NUMBER_OF_CHARLIEPLEXED_VALUE_INDICATOR_LEDS-1;
		}
	}
	else { // Futureproofing, in case more options are added to ValueChange
		return;
	}
	this->current_setting_value = this->possible_setting_values[this->current_setting_value_index];
	this->update_display_to_show_current_setting_value();
};



