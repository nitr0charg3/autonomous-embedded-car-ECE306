//------------------------------------------------------------------------------
//
//  Description: Contains Switches ISRs
//
//  Jack Sterka
//  9/25/2025
//  Built with Code Composer Version: CCS12.8.0.00007_win64
//
//------------------------------------------------------------------------------

#include  "msp430.h"
#include  "include/functions.h"
#include  "include/LCD.h"
#include  "include/ports.h"
#include  "include/macros.h"
#include  <string.h>




volatile unsigned char sw1_position = RELEASED;    // stores position of switch
volatile unsigned char sw1_debounce = DEBOUNCE_OFF;
extern volatile unsigned int debounce_count_SW1;
volatile unsigned char sw2_position = RELEASED;
volatile unsigned char sw2_debounce = DEBOUNCE_OFF;
extern volatile unsigned int debounce_count_SW2;
volatile unsigned char sw1_press_count = 0;
volatile unsigned char sw2_press_count = 0;
volatile unsigned char sw1_press;
volatile unsigned char sw2_press;
volatile unsigned char switch_states;

//-------------------------------------------------------------------------------------------
//
// Switch 1 interrupt
//
// Globals: sw1_position, sw1_debounce, sw1_press, sw1_press_count, debounce_count_SW1
//------------------------------------------------------------------------------------------
#pragma vector = PORT4_VECTOR
__interrupt void switchP4_interrupt(void){
// Switch 1
    if (P4IFG & SW1)
    {
        // 1. Disable Switch 1
        P4IE &= ~SW1;                // Disable Switch 1 interrupt
        // 2. Clear Switch 1 Flag
        P4IFG &= ~SW1;               // Clear pending Switch 1 interrupts
        // 3. Clear TimerB0 Interrupt Flag for Capture Compare Register 1
        TB0CCTL1 &= ~CCIFG;             // Clear pending timer interrupts
        // 4. Update SW1, Add Interval to TB0R for TB0CCR1
        sw1_position = PRESSED;      // Switch has been pressed
        debounce_count_SW1 = 0;      // Reset Debounce time
        sw1_debounce = DEBOUNCE_ON;  // Switch in Debounce mode
        TB0CCR1 = TB0R + TB0CCR1_INTERVAL; // Set next timer interrupt time
        // 5. Enable Debounce Timer
        TB0CCTL1 |= CCIE;                // enable SW1 debounce interrupt

        switch_states |= SW1; // Identify switch has been pressed
        sw1_press_count++;
        sw1_press = sw1_press_count;
    }


}
//-------------------------------------------------------------------------------------------
//
// Switch 2 interrupt
//
// Globals: sw2_position, sw2_debounce, debounce_count_SW2, sw2_press, sw2_press_count
//------------------------------------------------------------------------------------------
#pragma vector = PORT2_VECTOR
__interrupt void switchP2_interrupt(void){
// Switch 2
    if ((P2IFG & SW2))
    {
        // 1. Disable Switch 2
        P2IE &= ~SW2;                // Disable Switch 2 interrupt
        // 2. Clear Switch 1 Flag
        P2IFG &= ~SW2;               // Clear pending Switch 2 interrupts
        // 3. Clear TimerB0 Interrupt Flag for Capture Compare Register 2
        TB0CCTL2 &= ~CCIFG;             // Clear pending timer interrupts
        // 4. Update SW1, Add Interval to TB0R for TB0CCR1
        sw2_position = PRESSED;      // Switch has been pressed
        debounce_count_SW2 = 0;      // Reset Debounce time
        sw2_debounce = DEBOUNCE_ON;  // Switch in Debounce mode
        TB0CCR2 = TB0R + TB0CCR2_INTERVAL; // Set next timer interrupt time
        // 5. Enable Debounce Timer
        TB0CCTL2 |= CCIE;                // enable SW1 debounce interrupt
        switch_states |= SW2; // Identify switch has been pressed
        sw2_press_count++;
        sw2_press = sw2_press_count;
    }


}

