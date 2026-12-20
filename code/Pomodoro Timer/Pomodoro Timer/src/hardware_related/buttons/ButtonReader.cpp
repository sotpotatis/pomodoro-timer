#include "../../../include/hardware_related/buttons/ButtonReader.hpp"
#include "../../../include/hardware_related/adc/adc_utilities.h"
#include "../../../include/hardware_related/buttons/button_multiplexing.h"
#include "../../../include/hardware_constants.h"


ButtonReader::ButtonReader(): 
	button_event_notifier()
	, button_counts()
	, debounced_counts()
	, button_debounced()
	, button_held()
	, button_tapped() 
{
	for (int i = 0; i < NUMBER_OF_BUTTONS; i++){
		button_counts[i] = 0;
		debounced_counts[i] = 0;
		button_debounced[i] = 0;
		button_held[i] = 0;
		button_tapped[i] = 0;
	}
};
	
void ButtonReader::initialize_hardware(){
	// Set up ADC on chosen pin, in Free Running Mode, with no Interrupts
	// and the chosen prescaler
	set_up_adc(BUTTON_ADC_PIN, 0, 1, 0, ADC_PRESCALER_VALUE);	
};

void ButtonReader::start_continously_reading_buttons(Timer& timer){
	timer.subscribe_to_periodic_callbacks(*this, BUTTON_SAMPLE_RATE_MS);
};

void ButtonReader::send_out_new_button_related_notifications(){
	for (int i = 0; i < NUMBER_OF_BUTTONS; i++){
		// The corresponding integer values for each entry in the Button enum
		// follows the exact same numbering as the index counter. 
		Button current_button_enum_value = (Button) i;
		if (this->button_tapped[i]){
			this->button_tapped[i] = 0;
			this->button_event_notifier.notify_about_button_press(current_button_enum_value, SHORT_PRESS);
		}
		if (this->button_held[i]){
			this->button_held[i] = 0;
			this->button_event_notifier.notify_about_button_press(current_button_enum_value, LONG_PRESS);
		}
	}
};

void ButtonReader::notify_about_timeout() {
	uint8_t current_adc_value = read_current_adc_value();
	uint8_t current_adc_button = get_current_adc_button(current_adc_value);
	update_button_states(this->button_counts, this->debounced_counts, this->button_debounced, 
	this->button_tapped, this->button_held, current_adc_button);
	this->send_out_new_button_related_notifications();
};