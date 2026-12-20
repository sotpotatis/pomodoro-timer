#pragma once
#include "./ButtonEventTypes.hpp"
// An interface that should be implemented for classes that want to be notified to button press events (i.e. when
// a user presses one of the physical buttons of the Pomodoro Timer PCB).
// Subscriptions to notifications are registered via ButtonReader (see ButtonReader.hpp).
// "Be notified" means that the function notify_about_button_press is called.

struct ButtonEventHandler {
	public:
		virtual void notify_about_button_press(const Button& pressed_button, const Duration& pressing_duration) = 0;
	
		// Note: This will also disable moving (see Screen.hpp)
		ButtonEventHandler(const ButtonEventHandler&) = delete;
		ButtonEventHandler& operator=(const ButtonEventHandler&) = delete;

	protected:
		ButtonEventHandler() = default;
		// Disables destruction of derivatives through the base pointer
		~ButtonEventHandler() = default;
};