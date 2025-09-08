
#include <stdint.h>
#include "tm4c123gh6pm.h"

#define RED_LED   0x02        // PF1
#define DELAY_500MS     (8000000-1) // 500ms delay (for 16 MHz clock)

int main(void) {
    // Enable clock for Port F
    SYSCTL_RCGCGPIO_R |= 0x20;
    while ((SYSCTL_PRGPIO_R & 0x20) == 0);  // wait for port ready

    // Configure PF1 as output (red LED)
    GPIO_PORTF_DIR_R |= RED_LED;
    GPIO_PORTF_DEN_R |= RED_LED;

    // Configure SysTick
    NVIC_ST_RELOAD_R = DELAY_500MS;              // Reload for 1s
    NVIC_ST_CTRL_R = 0x05;  // Enable SysTick

    while (1) {
        // Wait until COUNT flag (bit 16) is set
        while ((NVIC_ST_CTRL_R & 0x10000) == 0);

        // Toggle LED
        GPIO_PORTF_DATA_R ^= RED_LED;
    }
}

/* STRELOAD = ..
   STCTRL |= (1<<2);
   while (1) {
        STCTRL |= 1;
        x=0;
            while(x==0)
            {
                x = STCTRL & (1<<16)
            }
        PORTF ^= RED_LED;
        //disable timer
        STCTRL &= ~ENABLE;
        STCURRENT = 0x0;
        STCTRL |= ENABLE;
    }
*/
