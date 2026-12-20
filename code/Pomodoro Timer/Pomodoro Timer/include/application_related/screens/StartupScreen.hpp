#pragma once
#include "../Screen.hpp"
#include "../../hardware_related/leds/LEDController.hpp"
#include "../../hardware_related/buttons/ButtonReader.hpp"
#include "../../hardware_related/buttons/ButtonEventNotifier/ButtonEventHandler.hpp"
#include "../../hardware_related/timer/Timer.hpp"
#include "../../hardware_related/timer/TimerNotifiable.hpp"
#include "../ScreenSwitcher.hpp"

class Screens;
struct StartupScreen: Screen, TimerNotifiable, ButtonEventHandler {
private:
  LEDController& led_controller;
  ScreenSwitcher& screen_switcher;
  Timer& timer;
  ButtonReader& button_reader;
  Screens& screens;
public:
  StartupScreen(LEDController& led_controller, ScreenSwitcher& screen_switcher, Timer& timer, ButtonReader& button_reader, Screens& screens);
  void on_transition_to() override;
  void on_transition_from() override;
  void notify_about_timeout() override;
  void notify_about_button_press(const Button& pressed_button, const Duration& pressing_duration) override;
};
