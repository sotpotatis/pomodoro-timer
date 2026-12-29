#pragma once
#include "../Screen.hpp"
#include "../../hardware_related/leds/LEDController.hpp"
#include "../../hardware_related/timer/Timer.hpp"
#include "../../hardware_related/timer/TimerNotifiable.hpp"
#include "../ScreenSwitcher.hpp"

class Screens;
struct StartupAnimationScreen: Screen, TimerNotifiable {
public:
  StartupAnimationScreen(LEDController& led_controller, ScreenSwitcher& screen_switcher, Timer& timer, Screens& screens);
  void on_transition_to() override;
  void notify_about_timeout() override;
private:
	LEDController& led_controller;
	ScreenSwitcher& screen_switcher;
	Timer& timer;
	Screens& screens;
	int next_led_to_turn_on;
};
