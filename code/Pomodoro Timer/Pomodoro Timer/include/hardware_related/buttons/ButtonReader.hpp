#pragma once

#include "./ButtonEventNotifier/ButtonEventNotifier.hpp"
#include "./../timer/TimerNotifiable.hpp"
#include "./../timer/Timer.hpp"


struct ButtonReader : TimerNotifiable {
	public:
		ButtonReader();
		ButtonEventNotifier button_event_notifier;

		void initialize_hardware();
		void start_continously_reading_buttons(Timer& timer);
		void notify_about_timeout() override;
		void send_out_new_button_related_notifications();
	private:
		// ButtonReader calls an Assembly-written library to detect button presses (button_multiplexing.S)
		// This library requires 5 pointers to uint8_t-arrays.
		uint8_t button_counts[NUMBER_OF_BUTTONS];
		uint8_t debounced_counts[NUMBER_OF_BUTTONS];
		uint8_t button_debounced[NUMBER_OF_BUTTONS];
		uint8_t button_held[NUMBER_OF_BUTTONS];
		uint8_t button_tapped[NUMBER_OF_BUTTONS];
};