#include "../../../include/hardware_related/leds/LEDController.hpp"
#include "../../../include/hardware_related/leds/charlieplexing.h"
#include "../../../include/software_constants.h"

LEDController::LEDController() : current_led_being_shown(0) {
	this->set_all_leds(OFF);
}

void LEDController::set_led(const LED led_to_set, const PowerState state_to_set){
	led_states[led_to_set] = state_to_set;
};

void LEDController::set_all_leds(const PowerState state_to_set){
	for (int i = 0; i< NUMBER_OF_CHARLIEPLEXED_LEDS; i++){
		led_states[i] = state_to_set;
	}
}

void LEDController::notify_about_timeout(){	
	turn_off_all_charlieplexed_leds();
    if (led_states[current_led_being_shown] == ON){
		turn_on_charlieplexed_led(current_led_being_shown);
	}
	current_led_being_shown = (current_led_being_shown+1) % NUMBER_OF_CHARLIEPLEXED_LEDS;
};


void LEDController::start_continously_refreshing_display(Timer& timer){
	timer.subscribe_to_periodic_callbacks(*this, LEDS_REFRESH_RATE_MS);
};
