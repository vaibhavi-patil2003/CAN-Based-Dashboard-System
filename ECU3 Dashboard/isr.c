
#include <xc.h>
#include "isr.h"
#include "message_handler.h"

void __interrupt() isr(void)
{
    if(TMR0IF)
    {
        TMR0 += 8;

        if(++blink_count >= 500)
        {
            blink_count = 0;
            led_state = !led_state;

            switch(status)
            {
                case 'L':

                    if(led_state)
                        LEFT_IND_ON();
                    else
                        LEFT_IND_OFF();

                    RIGHT_IND_OFF();
                    break;

                case 'R':

                    if(led_state)
                        RIGHT_IND_ON();
                    else
                        RIGHT_IND_OFF();

                    LEFT_IND_OFF();
                    break;

                default:

                    LEFT_IND_OFF();
                    RIGHT_IND_OFF();
                    break;
            }
        }

        TMR0IF = 0;
    }
}