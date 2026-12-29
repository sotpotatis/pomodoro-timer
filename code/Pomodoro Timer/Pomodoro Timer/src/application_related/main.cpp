#include <avr/interrupt.h>

#include "../../include/application_related/Screens.hpp"
#include "../../include/application_related/ScreenSwitcher.hpp"
#include "../../include/hardware_related/leds/LEDController.hpp"
#include "../../include/hardware_related/buttons/ButtonReader.hpp"
#include "../../include/hardware_related/leds/LEDNames.hpp"


Timer timer;
	
ISR(TIM0_COMPA_vect) {
	timer.tick();
}

int main(){
	LEDController led_controller;
	ScreenSwitcher screen_switcher;
	ButtonReader button_reader;
	TimerSettings timer_settings;
	button_reader.initialize_hardware();
	button_reader.start_continously_reading_buttons(timer);
	
	Screens screens {led_controller, screen_switcher, timer, button_reader, timer_settings};
	timer.initialize_hardware();
	
	led_controller.start_continously_refreshing_display(timer);
	
	screen_switcher.switch_screen(screens.startup_animation);
	while (true){
		timer.handle_new_events();
	}
}
