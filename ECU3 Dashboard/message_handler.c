
#include <xc.h>
#include <string.h>
#include "message_handler.h"
#include "msg_id.h"
#include "can.h"
#include "clcd.h"
#include"isr.h"


volatile unsigned char led_state = LED_OFF, status = 'O';
volatile unsigned int blink_count = 0;


void handle_speed_data(uint8_t *data, uint8_t len)
{
    //Implement the speed function
    //print the data string in a dedicated section of the clcd.
     char str[9];
    unsigned char i;

    if(len > 8)
        len = 8;

    for(i = 0; i < len; i++)
    {
        str[i] = data[i];
    }

    str[len] = '\0';

    
    clcd_print(str, LINE2(0));
}

void handle_gear_data(uint8_t *data, uint8_t len) 
{
    //Implement the gear function
    //print it as g1,g2 and n and r
    //concatenate the received data string with g if the received value is 1 to 6
   char gear_str[3];

  

    if(data[0] >= '1' && data[0] <= '6')
    {
        clcd_print("G", LINE2(4));
        clcd_print(data, LINE2(5));
    }
    else if(data[0] == 'N')
    {
        clcd_print("N ", LINE2(4));
    }
    else if(data[0] == 'R')
    {
        clcd_print("R ", LINE2(4));
    }
}

void handle_rpm_data(uint8_t *data, uint8_t len) 
{
    //Implement the rpm function
    char rpm_str[9];
    unsigned char i;

    if(len > 8)
        len = 8;

    for(i = 0; i < len; i++)
    {
        rpm_str[i] = data[i];
    }

    rpm_str[len] = '\0';

    
    clcd_print(rpm_str, LINE2(7));

}

void handle_engine_temp_data(uint8_t *data, uint8_t len) 
{
    //Implement the temperature function
}



    //Implement the indicator function
    //print off,left,right
    //check the condition
    //indicator should blink in the ecu3 as well.
void handle_indicator_data(uint8_t *data, uint8_t len)
{
    status=data[0];
    
    switch(status)
    {
        case 'L':
            clcd_print("<-", LINE2(12));
            break;

        case 'R':
            clcd_print("->", LINE2(12));
            break;

        default:
            clcd_print("OF", LINE2(12));

            LEFT_IND_OFF();
            RIGHT_IND_OFF();
            break;
    }
}


void process_canbus_data() 
{   
    //process the CAN bus data
    uint16_t msg_id=0;
    uint8_t len=0;
    uint8_t str[9];
    str[0]='\0';
    can_receive(&msg_id,str,&len);
    if(len == 0)
    {
        return;
    }
    str[len]='\0';
    switch(msg_id)
    {
        case SPEED_MSG_ID:
            handle_speed_data(str,len);
            break;
        case GEAR_MSG_ID:
            handle_gear_data(str,len);
            break;
        case RPM_MSG_ID:
            handle_rpm_data(str,len);
            break;
        case INDICATOR_MSG_ID:
            handle_indicator_data(str,len);      
    }
    
}
