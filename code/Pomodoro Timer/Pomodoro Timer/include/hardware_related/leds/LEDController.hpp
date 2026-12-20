#pragma once

#include <stdint.h>
#include "charlieplexing.h"
#include "./../timer/TimerNotifiable.hpp"
#include "./../timer/Timer.hpp"


struct LEDController : TimerNotifiable {
private:
  bool led_is_turned_on[NUMBER_OF_CHARLIEPLEXED_LEDS]; // NUMBER_OF_CHARLIEPLEXED_LEDS defined in charlieplexing.h
  int current_led_being_shown;
  bool led_number_is_valid(uint8_t led_number);
public:
  LEDController();
 
  // This function will be scheduled to run at a 1ms interval if you call start_continously_refreshing_display.
  // Brief background: This project uses 5 pins to control 15 LEDs. This is possible due to a technique called
  // "Charlieplexing". To have multiple LEDs appear lit at the same time, we must light them up individually at speeds quick
  // enough to fool the eye that they're all lit at the same time!
  // Calling this function as recommended above will quickly cycle over each LED so that those who should be lit up appear
  // lit up at the same time to the eye.  
  
  void turn_on_led(uint8_t led_number);
  
  void turn_off_led(uint8_t led_number);
  
  void start_continously_refreshing_display(Timer& timer);
  
  void notify_about_timeout() override;
  
};
