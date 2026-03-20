//------------------------------------------------------------------------------
//
//  Description: Initializes Timers B0-B3
//
//  Jack Sterka
//  10/5/2025
//  Built with Code Composer Version: CCS12.8.0.00007_win64
//
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Timer B0 initialization sets up both B0_0, B0_1-B0_2 and overflow


#include  "msp430.h"
#include  <string.h>
#include  "include/functions.h"
#include  "include/LCD.h"
#include  "include/ports.h"
#include  "include/macros.h"


extern volatile unsigned int move_count;

// Timer B0 Initialization
void Init_Timer_B0(void) {
 TB0CTL = TBSSEL__SMCLK; // SMCLK source

 TB0CTL |= TBCLR; // Resets TB0R, clock divider, count direction
 TB0CTL |= MC__CONTINOUS; // Continuous up
 TB0CTL |= ID__8; // Divide clock by 8
 TB0EX0 = TBIDEX__8; // Divide clock by an additional 8
 // Display Timer
 TB0CCR0 = TB0CCR0_INTERVAL; // CCR0
 TB0CCTL0 |= CCIE; // CCR0 enable interrupt
 // Switch 1 Debounce Timer
 TB0CCR1 = TB0CCR1_INTERVAL; // CCR1
 TB0CCTL1 &= ~CCIE; // CCR1 enable interrupt
 // Switch 2 Debounce Timer
 TB0CCR2 = TB0CCR2_INTERVAL; // CCR2
 TB0CCTL2 &= ~CCIE; // CCR2 enable interrupt

 TB0CTL |= TBIE; // Enable Overflow Interrupt
 TB0CTL &= ~TBIFG; // Clear Overflow Interrupt flag
}

// Timer B1 Initialization
void Init_Timer_B1(void) {
 TB1CTL = TBSSEL__SMCLK; // SMCLK source
 TB1CTL |= TBCLR; // Resets TB0R, clock divider, count direction
 TB1CTL |= MC__CONTINOUS; // Continuous up
 TB1CTL |= ID__8; // Divide clock by 8

 TB1EX0 = TBIDEX__8; // Divide clock by an additional 8
 TB1CCR0 = TB1CCR0_INTERVAL; // CCR0
 TB1CCTL0 |= CCIE; // CCR0 enable interrupt
TB1CCR1 = TB1CCR1_INTERVAL; // CCR1
TB1CCTL1 &= ~CCIE; // CCR1 enable interrupt
// TB1CCR2 = TB1CCR2_INTERVAL; // CCR2
// TB1CCTL2 |= CCIE; // CCR2 enable interrupt
 TB1CTL &= ~TBIE; // Disable Overflow Interrupt
 TB1CTL &= ~TBIFG; // Clear Overflow Interrupt flag
}
//------------------------------------------------------------------------------




// Timer B2 Initialization
void Init_Timer_B2(void) {
 TB2CTL = TBSSEL__SMCLK; // SMCLK source
 TB2CTL |= TBCLR; // Resets TB2R, clock divider, count direction
 TB2CTL |= MC__CONTINOUS; // Continuous up
 TB2CTL |= ID__8; // Divide clock by 8

 TB2EX0 = TBIDEX__8; // Divide clock by an additional 8
 TB2CCR0 = TB2CCR0_INTERVAL; // CCR0
 TB2CCTL0 &= ~CCIE; // CCR0 enable interrupt
 TB2CCR1 = TB2CCR1_INTERVAL; // CCR1
 TB2CCTL1 |= CCIE; // CCR1 enable interrupt
// TB2CCR2 = TB2CCR2_INTERVAL; // CCR2
// TB2CCTL2 |= CCIE; // CCR2 enable interrupt
 TB2CTL &= ~TBIE; // Disable Overflow Interrupt
 TB2CTL &= ~TBIFG; // Clear Overflow Interrupt flag
}
//------------------------------------------------------------------------------



// Timer B3 Initialization
void Init_Timer_B3(void) {
//------------------------------------------------------------------------------
// SMCLK source, up count mode, PWM Right Side
// TB3.1 P6.1 L_FORWARD
// TB3.2 P6.2 R_FORWARD
// TB3.3 P6.3 L_REVERSE
// TB3.4 P6.4 R_REVERSE
// TB3.5 P6.5 LCD_BACKLITE
//------------------------------------------------------------------------------
 TB3CTL = TBSSEL__SMCLK; // SMCLK
 TB3CTL |= MC__UP; // Up Mode
 TB3CTL |= TBCLR; // Clear TAR

 PWM_PERIOD = WHEEL_PERIOD; // PWM Period [Set this to 50005]

 TB3CCTL1 = OUTMOD_7; // CCR1 reset/set
 LEFT_FORWARD_SPEED = WHEEL_OFF; // P6.1 Left Forward OFF
 // LEFT_FORWARD_SPEED = SLOW_LEFT; // P6.1 Left Forward PWM duty cycle

 TB3CCTL2 = OUTMOD_7; // CCR2 reset/set
 RIGHT_FORWARD_SPEED = WHEEL_OFF; // P6.2 Right Forward PWM duty cycle
 // RIGHT_FORWARD_SPEED = SLOW_RIGHT; // P6.2 Right Forward PWM duty cycle

 TB3CCTL3 = OUTMOD_7; // CCR3 reset/set
 LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Left Reverse PWM duty cycle

 TB3CCTL4 = OUTMOD_7; // CCR4 reset/set
 RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Right Reverse PWM duty cycle

 TB3CCTL5 = OUTMOD_7; // CCR5 reset/set
 // LCD_BACKLITE_DIMING = PERCENT_50; // P6.5 LCD_BACKLITE On Dimming percent
 LCD_BACKLITE_DIMING = 0; // P6.5 LCD_BACKLITE On Dimming percent
//------------------------------------------------------------------------------
}
//------------------------------------------------------------------------------
// Name: Start_Move_Timer
//
// Description: Enables Timer used for movement (TB2CCR0) for amount of time
//------------------------------------------------------------------------------
void Start_Move_Timer(unsigned int time)
{
    TB2CCTL0 &= ~CCIFG;             // Clear pending timer interrupts
    TB2CCR0 = TB2R + TB2CCR0_INTERVAL; // Set next timer interrupt time
    TB2CCTL0 |= CCIE;           // Enable Pause Timer interrupt
    move_count = time;                // Counter for timer cycles

}
//------------------------------------------------------------------------------
// Name: Start_Move_Timer
//
// Description: Enables Timer used for pauses (TB1CCR1)
//------------------------------------------------------------------------------
void Start_Pause_Timer()
{
    TB1CCTL1 &= ~CCIFG;             // Clear pending timer interrupts
    TB1CCR1 = TB1R + TB1CCR1_INTERVAL; // Set next timer interrupt time
    TB1CCTL1 |= CCIE;           // Enable Pause Timer interrupt

}
// Initialize all Timers
void Init_Timers(void)
{
    Init_Timer_B0();
    Init_Timer_B1();
    Init_Timer_B2();
    Init_Timer_B3();

}
