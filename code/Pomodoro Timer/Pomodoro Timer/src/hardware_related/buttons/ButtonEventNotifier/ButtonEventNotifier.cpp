#include "../../../../include/hardware_related/buttons/ButtonEventNotifier/ButtonEventNotifier.hpp"

ButtonEventNotifier::ButtonEventNotifier() : subscribers() {};

void ButtonEventNotifier::subscribe_to_button_press_events(ButtonEventHandler& subscriber, const Button pressed_button, const Duration pressing_duration){
	this->subscribers[pressed_button][pressing_duration] = &subscriber;
};

void ButtonEventNotifier::subscribe_to_button_press_events(ButtonEventHandler& subscriber, uint8_t button_bitmask, uint8_t duration_bitmask){
	bool subscribe_to_short_press = (duration_bitmask & (1 << SHORT_PRESS)) != 0;
	bool subscribe_to_long_press = (duration_bitmask & (1 << LONG_PRESS)) != 0;
	for (int i = 0; i < NUMBER_OF_BUTTONS; i++){
		uint8_t current_button_mask = (1 << i);
		if ((button_bitmask & current_button_mask) != 0){
			if (subscribe_to_short_press) this->subscribers[i][SHORT_PRESS] = &subscriber;
			if (subscribe_to_long_press) this->subscribers[i][LONG_PRESS] = &subscriber;
		}
	}
}

void ButtonEventNotifier::remove_all_subscriptions(){
	for (int i = 0; i < NUMBER_OF_BUTTONS; i++){
		for (int j = 0; j < NUMBER_OF_DURATIONS; j++){
			this->subscribers[i][j] = nullptr;
		}
	}
};

void ButtonEventNotifier::notify_about_button_press(const Button pressed_button, const Duration pressing_duration){
	if (this->subscribers[pressed_button][pressing_duration] != nullptr){
		this->subscribers[pressed_button][pressing_duration]->notify_about_button_press(pressed_button, pressing_duration);
	}
};