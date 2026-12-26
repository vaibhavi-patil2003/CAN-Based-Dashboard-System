/*
Name - Vaibhavi Patil
Description - CAN based Automotive dashboard
*/


#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#define _XTAL_FREQ 20000000UL

void init_config()
{
    //configure led
    //configure dkp
    //configure adc
    //configure uart
    TRISB &= ~0xC3;   // RB7,RB6,RB1,RB0 as outputs
    PORTB &= 0x00;   // Turn all indicator LEDs off
    init_adc();
    init_digital_keypad();
    init_can();
    
}

void my_itoa(unsigned int rpm, char *str)
{
    str[0] = (rpm / 1000) + '0';
    str[1] = ((rpm / 100) % 10) + '0';
    str[2] = ((rpm / 10) % 10) + '0';
    str[3] = (rpm % 10) + '0';
    str[4] = '\0';
}


int main(void)
{
    init_config();

    while(1)
    {
        unsigned int rpm;
        IndicatorStatus indicator;
        char str_rpm[5];

        rpm = get_rpm();
        indicator = process_indicator();

      

        my_itoa(rpm, str_rpm);
        

       //while(TXB0REQ);

        can_transmit(RPM_MSG_ID, (uint8_t *)str_rpm, 4);
        __delay_ms(10);

        //while(TXB0REQ);
        //store indicator information in a string
        unsigned char ind[2];
        if(indicator==e_ind_off)
            ind[0]='O';
        else if(indicator==e_ind_left)
            ind[0]='L';
        else if(indicator==e_ind_right)
            ind[0]='R';
        ind[1]='\0';

        can_transmit(INDICATOR_MSG_ID, (uint8_t *)ind, 1);
        __delay_ms(10);
    }
}
