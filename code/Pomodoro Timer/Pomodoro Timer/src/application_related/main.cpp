#include <avr/interrupt.h>

#include "../../include/application_related/Screens.hpp"
#include "../../include/application_related/ScreenSwitcher.hpp"
#include "../../include/hardware_related/leds/LEDController.hpp"
#include "../../include/hardware_related/buttons/ButtonReader.hpp"


Timer timer;
	
ISR(TIM0_COMPA_vect) {
	timer.tick();
}

int main(){
	LEDController led_controller;
	ScreenSwitcher screen_switcher;
	ButtonReader button_reader;
	button_reader.initialize_hardware();
	button_reader.start_continously_reading_buttons(timer);
	
	Screens screens {led_controller, screen_switcher, timer, button_reader};
	timer.initialize_hardware();
	
	for (int i = 0; i < 15; i++){
		led_controller.turn_on_led(i);
	}
	led_controller.start_continously_refreshing_display(timer);
	
	screen_switcher.switch_screen(screens.startup_screen);
	while (true){
		timer.handle_new_events();
	}
}
