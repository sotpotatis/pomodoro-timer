#pragma once
#include "./ButtonEventTypes.hpp"
#include "./ButtonEventHandler.hpp"

struct ButtonEventNotifier {
	public:
		void subscribe_to_button_press_events(ButtonEventHandler& subscriber, const Button& pressed_button, const Duration& pressing_duration);
		void remove_all_subscriptions();
		void notify_about_button_press(const Button& pressed_button, const Duration& pressing_duration);
		ButtonEventNotifier();
	private:
		ButtonEventHandler* subscribers[NUMBER_OF_BUTTONS][NUMBER_OF_DURATIONS];
};