#pragma once
#include "./screens/StartupAnimationScreen.hpp"
#include "./screens/settings/TimerSettingScreen.hpp"

#include "../hardware_related/leds/LEDController.hpp"
#include "../hardware_related/timer/Timer.hpp"
#pragma once
#include "../hardware_related/buttons/ButtonReader.hpp"
#include "./ScreenSwitcher.hpp"
#include "./Screen.hpp"
#include "./TimerSettings.hpp"

struct Screens {
	public:
		StartupAnimationScreen startup_animation;
		TimerSettingScreen set_work_time;
		TimerSettingScreen set_break_time;
		TimerSettingScreen set_number_of_repetitions;
		
		// Constructs all screens used in the application. The arguments are dependencies that are required by
		// the constructors of the application screen classes.
		Screens(LEDController& led_controller, ScreenSwitcher& screen_switcher, Timer& timer, ButtonReader& button_reader, TimerSettings& timer_settings);
};