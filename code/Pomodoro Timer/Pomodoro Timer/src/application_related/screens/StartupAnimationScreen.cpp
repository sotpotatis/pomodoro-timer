#include "../../../include/application_related/screens/StartupAnimationScreen.hpp"
#include "../../../include/application_related/Screens.hpp"

StartupAnimationScreen::StartupAnimationScreen(LEDController& led_controller, ScreenSwitcher& screen_switcher, Timer& timer, Screens& screens) 
: led_controller(led_controller)
, screen_switcher(screen_switcher)
, timer(timer)
, screens(screens),
next_led_to_turn_on (0) {};

void StartupAnimationScreen::on_transition_to(){
	this->led_controller.set_all_leds(OFF);
	this->timer.subscribe_to_periodic_callbacks(*this, 250);
}

void StartupAnimationScreen::notify_about_timeout(){
	if (next_led_to_turn_on == NUMBER_OF_CHARLIEPLEXED_LEDS) {
		this->timer.unsubscribe_from_periodic_callbacks(*this);
		this->screen_switcher.switch_screen(screens.set_work_time);
	}
	else {
		this->led_controller.set_led(static_cast<LED>(next_led_to_turn_on), ON);
		next_led_to_turn_on++;
	}
}

