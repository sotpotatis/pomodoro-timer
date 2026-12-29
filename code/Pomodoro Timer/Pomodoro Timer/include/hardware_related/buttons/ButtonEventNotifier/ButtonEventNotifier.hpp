#pragma once
#include "./ButtonEventTypes.hpp"
#include "./ButtonEventHandler.hpp"

struct ButtonEventNotifier {
	public:
		void subscribe_to_button_press_events(ButtonEventHandler& subscriber, Button pressed_button, Duration pressing_duration);
		// Allows you to subscribe to multiple button presses and durations at the same time.
		// button_bitmask should be a NUMBER_OF_BUTTONS bitstring. One example is (1 << LEFT_BUTTON) | (1 << RIGHT_BUTTON).
		// duration_bitmask should be a NUMBER_OF_DURATIONS bitstring. Try (1 << SHORT_PRESS) | (1 << LONG_PRESS)
		void subscribe_to_button_press_events(ButtonEventHandler& subscriber, uint8_t button_bitmask, uint8_t duration_bitmask);
		void remove_all_subscriptions();
		void notify_about_button_press(Button pressed_button, Duration pressing_duration);
		ButtonEventNotifier();
	private:
		ButtonEventHandler* subscribers[NUMBER_OF_BUTTONS][NUMBER_OF_DURATIONS];
};