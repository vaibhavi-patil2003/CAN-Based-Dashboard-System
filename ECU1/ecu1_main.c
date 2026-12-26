/*
Name - Vaibhavi Patil
Description - CAN based Automotive dashboard
*/


#include "adc.h"
#include "can.h"
#include "ecu1_sensor.h"
#include "msg_id.h"
#define _XTAL_FREQ 20000000

void init_config()
{
    init_adc();
    init_digital_keypad();
    init_can();
}
void my_itoa(unsigned int speed, char *str)
{
    str[0] = (speed / 100) + '0';
    str[1] = ((speed / 10) % 10) + '0';
    str[2] = (speed % 10) + '0';
    str[3] = '\0';
}
int main()
{
    //Call the functions
    //initialize the peripherals
    init_config();
    //call the functions get speed and get gear
    while(1)
    {
        unsigned int speed=get_speed();
        unsigned char gear=get_gear_pos();
    
        //print using uart
        char str_speed[4];
       
        //convert the integer speed value into string use itoa
        my_itoa(speed,str_speed);
        can_transmit(SPEED_MSG_ID, (uint8_t *)str_speed, 3);
        __delay_ms(10);
        unsigned char str_gear[2];
        str_gear[0]=gear;
        str_gear[1]='\0';

        can_transmit(GEAR_MSG_ID, (uint8_t *)str_gear, 1);
       // while(TXB0REQ);     // wait until transmitted
        __delay_ms(10);
        
    }
}
