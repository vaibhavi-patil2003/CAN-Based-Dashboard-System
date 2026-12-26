

#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "uart.h"

uint16_t get_rpm()
{
    //Implement the rpm function
    unsigned int rpm=read_adc(RPM_ADC_CHANNEL);
    return (uint16_t)(((unsigned long)rpm * 6000) / 1023);
}

uint16_t get_engine_temp()
{
    //Implement the engine temperature function
}

IndicatorStatus process_indicator(void)
{
    static IndicatorStatus indicator = e_ind_off;
    static unsigned int blink_count = 0;
    static unsigned char led_state = 0;

    unsigned char key;

    key = read_digital_keypad(STATE_CHANGE);

    /* Change mode on key press */
    if(key == SWITCH1)
    {
        indicator = e_ind_left;
    }
    else if(key == SWITCH2)
    {
        indicator = e_ind_right;
    }
    else if(key == SWITCH3)
    {
        indicator = e_ind_off;

        LEFT_IND_OFF();
        RIGHT_IND_OFF();
    }

    /* Blink generation */
    if(++blink_count >= 3)   // Adjust according to loop speed
    {
        blink_count = 0;
        led_state ^= 1;

        if(indicator == e_ind_left)
        {
            RIGHT_IND_OFF();

            if(led_state)
                LEFT_IND_ON();
            else
                LEFT_IND_OFF();
        }
        else if(indicator == e_ind_right)
        {
            LEFT_IND_OFF();

            if(led_state)
                RIGHT_IND_ON();
            else
                RIGHT_IND_OFF();
        }
        else
        {
            LEFT_IND_OFF();
            RIGHT_IND_OFF();
        }
    }

    return indicator;
}