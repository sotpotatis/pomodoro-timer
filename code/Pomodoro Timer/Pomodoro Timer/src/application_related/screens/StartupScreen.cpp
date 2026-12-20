#include "../../../include/application_related/screens/StartupScreen.hpp"

StartupScreen::StartupScreen(LEDController& led_controller, ScreenSwitcher& screen_switcher, Timer& timer, ButtonReader& button_reader, Screens& screens) 
: led_controller(led_controller)
, screen_switcher(screen_switcher)
, timer(timer)
, button_reader(button_reader)
, screens(screens) {};

void StartupScreen::on_transition_to(){
  this->led_controller.turn_on_led(0);
  this->timer.subscribe_to_periodic_callbacks(*this, 1000);
  this->button_reader.button_event_notifier.subscribe_to_button_press_events(*this, LEFT_BUTTON, SHORT_PRESS);
  this->button_reader.button_event_notifier.subscribe_to_button_press_events(*this, LEFT_BUTTON, LONG_PRESS);
  this->button_reader.button_event_notifier.subscribe_to_button_press_events(*this, RIGHT_BUTTON, SHORT_PRESS);
  this->button_reader.button_event_notifier.subscribe_to_button_press_events(*this, RIGHT_BUTTON, LONG_PRESS);
  this->button_reader.button_event_notifier.subscribe_to_button_press_events(*this, PRESET_BUTTON_1, SHORT_PRESS);
  this->button_reader.button_event_notifier.subscribe_to_button_press_events(*this, PRESET_BUTTON_1, LONG_PRESS);
  this->button_reader.button_event_notifier.subscribe_to_button_press_events(*this, PRESET_BUTTON_2, SHORT_PRESS);
  this->button_reader.button_event_notifier.subscribe_to_button_press_events(*this, PRESET_BUTTON_2, LONG_PRESS);
  this->button_reader.button_event_notifier.subscribe_to_button_press_events(*this, PRESET_BUTTON_3, SHORT_PRESS);
  this->button_reader.button_event_notifier.subscribe_to_button_press_events(*this, PRESET_BUTTON_3, LONG_PRESS);
}

void StartupScreen::on_transition_from(){
  // TODO
}

void StartupScreen::notify_about_timeout(){
	
}

void StartupScreen::notify_about_button_press(const Button& pressed_button, const Duration& pressing_duration){
	this->led_controller.turn_off_led(pressed_button);
};