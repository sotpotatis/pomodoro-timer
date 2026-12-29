#include "../../include/application_related/Screens.hpp"
#include "../../include/application_related/scales.hpp"

Screens::Screens(LEDController& led_controller, ScreenSwitcher& screen_switcher, Timer& timer, ButtonReader& button_reader, TimerSettings& timer_settings)
: startup_animation(led_controller, screen_switcher, timer, *this)
, set_work_time(led_controller, button_reader, screen_switcher, WORK_LED, timer_settings.work_time_minutes, WORK_AND_BREAK_TIME_SCALE)
, set_break_time(led_controller, button_reader, screen_switcher, BREAK_LED, timer_settings.break_time_minutes, WORK_AND_BREAK_TIME_SCALE)
, set_number_of_repetitions(led_controller, button_reader, screen_switcher, REPETITIONS_LED, timer_settings.number_of_repetitions, NUMBER_OF_REPETITIONS_SCALE)
{
	set_work_time.set_next_screen(&this->set_break_time);
	set_break_time.set_previous_and_next_screen(&this->set_work_time, &this->set_number_of_repetitions);
	set_number_of_repetitions.set_previous_screen(&this->set_break_time);
};
