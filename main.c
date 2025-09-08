#include <stdint.h>
#include "tm4c123gh6pm.h"

#define RED_LED    (1 << 1)   // PF1
#define BLUE_LED   (1 << 2)   // PF2
#define SW1        (1 << 4)   // PF4
#define DELAY_1S   (16000000 - 1)   // 1s delay @ 16MHz

int main(void) {
    // Enable clock for Port F
    SYSCTL_RCGCGPIO_R |= (1 << 5);
    while ((SYSCTL_PRGPIO_R & (1 << 5)) == 0);

    // Configure LEDs
    GPIO_PORTF_DIR_R |= (RED_LED | BLUE_LED);   // Outputs
    GPIO_PORTF_DEN_R |= (RED_LED | BLUE_LED);

    // Configure Switch SW1 (PF4)
    GPIO_PORTF_DIR_R &= ~SW1;   // Input
    GPIO_PORTF_DEN_R |= SW1;
    GPIO_PORTF_PUR_R |= SW1;   // Pull-up resistor

    // Configure SysTick
    NVIC_ST_CTRL_R = 0x05;               // Disable SysTick during setup
    NVIC_ST_RELOAD_R = DELAY_1S;       // 1s reload value
                 // Clear current
               // Enable SysTick, use system clock (no interrupt)

    while (1) {
        // ---- Task 1: RED LED toggling every 1s ----
        if (NVIC_ST_CTRL_R & 0x10000) {  // If COUNT flag set
            GPIO_PORTF_DATA_R ^= RED_LED; // Toggle RED LED
        }

        // ---- Task 2: BLUE LED follows S1 ----
        if ((GPIO_PORTF_DATA_R & SW1) == 0) {
            GPIO_PORTF_DATA_R |= BLUE_LED;   // SW1 pressed → Blue ON
        } else {
            GPIO_PORTF_DATA_R &= ~BLUE_LED;  // SW1 released → Blue OFF
        }
    }
}

