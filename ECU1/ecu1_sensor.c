
#include "ecu1_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "uart.h"

uint16_t get_speed()
{
    // Implement the speed function
    //read from the adc
    // convert the range from 0 - 1023 to 0 -200
    //return the speed value
    unsigned int speed=read_adc(SPEED_ADC_CHANNEL);
    return (uint16_t)(((unsigned long)speed * 200) / 1023);
    
}

unsigned char get_gear_pos(void)
{
    static unsigned char gear = 'N';
    unsigned char key;

    key = read_digital_keypad(STATE_CHANGE);

    if(key == GEAR_UP)
    {
        if(gear == 'N')
        {
            gear = '1';
        }
        else if(gear >= '1' && gear < ('0' + MAX_GEAR))
        {
            gear++;
        }
    }
    else if(key == GEAR_DOWN)
    {
        if(gear > '1' && gear <= ('0' + MAX_GEAR))
        {
            gear--;
        }
        else if(gear == '1')
        {
            gear = 'N';
        }
    }
    else if(key == COLLISION)
    {
        if(gear == 'N')
        {
            gear = 'R';
        }
        else if(gear == 'R')
        {
            gear = 'N';
        }
    }

    return gear;
}