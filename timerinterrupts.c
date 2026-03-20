//------------------------------------------------------------------------------
//
//  Description: Contains Timer ISRS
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

//globals

volatile unsigned int tick_count = 0;
volatile unsigned int debounce_count_SW1;
volatile unsigned int debounce_count_SW2;
extern volatile unsigned char update_display;
extern volatile unsigned char display_changed;
extern volatile unsigned char sw1_debounce;
extern volatile unsigned char sw2_debounce;
volatile unsigned int pause_count;
volatile unsigned char timerb1r1_state = NOTIME;
volatile unsigned int clock_timer = 0;
extern unsigned char on;

volatile unsigned int startup_count = 0;  // counts startup time to set when to power each individual component
extern unsigned char powerdone;

volatile unsigned int move_count = 0;
volatile unsigned char stop_flag = FALSE;


volatile unsigned char DAC_count = 0;
volatile unsigned char DAC_on = 0;
volatile unsigned int DAC_data;

volatile unsigned char ADC_state = 0;    // Determines which timer period to use for ADC conversion

volatile unsigned char ping = FALSE;
volatile unsigned int ping_count = 0;

#pragma vector = TIMER_B0_CCR0_VECTOR
__interrupt void TimerB0_CCR0_ISR(void){
//------------------------------------------------------------------------------
// TimerB0 0 Interrupt handler
//----------------------------------------------------------------------------

    if(display_changed)         // If display has been changed
    {
        update_display = 1;    // Update LCD display
    }
    if(powerdone == 0)         // If Power up has not finished
    {
    startup_count++;           // Increment startup counter
    }
    TB0CCR0 += TB0CCR0_INTERVAL; // Add Offset to TBCCR0
//----------------------------------------------------------------------------
}


#pragma vector= TIMER_B0_CCR1_2_OV_VECTOR
__interrupt void TimerB0_CCR1_2_OV_ISR(void){
//----------------------------------------------------------------------------
// TimerB0 1-2, Overflow Interrupt Vector (TBIV) handler
//----------------------------------------------------------------------------
 switch(__even_in_range(TB0IV,14)){
 case 0: break; // No interrupt
 case 2: // SW1 Debounce
     if(debounce_count_SW1 <= DEBOUNCE_TIME_SW1)
     debounce_count_SW1++;
     else{
         P4IFG &= ~SW1;               // Clear pending interrupt flags
         P4IE |= SW1;                 // Enable switch interrupt
         TB0CCTL1 &= ~CCIE;           // Disable Debounce Timer interrupt
         sw1_debounce = DEBOUNCE_OFF; // Update debounce state
     }
     TB0CCR1 += TB0CCR1_INTERVAL; // Add Offset to TBCCR1
 break;
 case 4: // SW2 Debounce
     if(debounce_count_SW2 <= DEBOUNCE_TIME_SW2)
     debounce_count_SW2++;
     else
     {
         P2IFG &= ~SW2;               // Clear pending interrupt flags
         P2IE |= SW2;                 // Enable switch interrupt
         TB0CCTL2 &= ~CCIE;           // Disable Debounce Timer interrupt
         sw2_debounce = DEBOUNCE_OFF; // Update debounce state
     }
     TB0CCR2 += TB0CCR2_INTERVAL; // Add Offset to TBCCR2

 break;
 case 14: // overflow DAC
     if (DAC_count == 3)
     {
         P2OUT   |=  DAC_ENB;                  // Value = High [enabled]
         DAC_on = TRUE;
         DAC_data = 4000;
         DAC_count = 4;

     }
     else if (DAC_count < 3){
         DAC_count++;                          // increment DAC_count;
     }

     // Step Up DAC to 4 V
     if((DAC_on == TRUE) && (DAC_data > DAC_Limit)){
         DAC_data = DAC_data - 50;
         SAC3DAT  = DAC_data;                  // Stepping DAC Output

     }
 break;
 default: break;
 }
//----------------------------------------------------------------------------
}


#pragma vector = TIMER_B1_CCR0_VECTOR
__interrupt void TimerB1_CCR0_ISR(void){
//------------------------------------------------------------------------------
// TimerB1 0 Interrupt handler
//----------------------------------------------------------------------------
// update ADC every 10 MS
    if(ADC_state == 0){
        //P2OUT |= IR_LED;     // Turn on IR LED
        ADC_state = 1;       // Change State
        TB1CCR0 += TWO_MS;   // Set next interrupt in 2 ms
    }
    else{
    ADCCTL0 |= ADCSC;       // Start next Sample
    TB1CCR0 += EIGHT_MS;    // Set next interrupt in 8 ms
    ADC_state = 0;          // Change State
    }

//----------------------------------------------------------------------------
}
#pragma vector = TIMER_B1_CCR1_2_OV_VECTOR
__interrupt void TimerB1_CCR1_2_OV_ISR(void){
//----------------------------------------------------------------------------
// TimerB1 1-2, Overflow Interrupt Vector (TBIV) handler
//----------------------------------------------------------------------------
 switch(__even_in_range(TB1IV,14)){
 case 0: break; // No interrupt
 case 2: // CCR1 not used
// Contains various pause times used throughout the projects of ECE306
     switch(timerb1r1_state)
     {

     case THREE_SEC:   // 3 Second Timer
         if(pause_count < WAIT_3_SEC)
         {
             pause_count++;               // increment pause counter
             TB1CCR1 += TB1CCR1_INTERVAL; // Add Offset to TBCCR2
         }
         else
         {
             TB1CCTL1 &= ~CCIE;          // Disable Pause timer
             timerb1r1_state = NOTIME;   // Set pause state to no time
             pause_count = 0;            // Set pause counter to 0
         }
     break;
     case ONE_SEC:    // 1 Second Timer
     if(pause_count < WAIT_1_SEC){
           pause_count++;               // increment pause counter
           TB1CCR1 += TB1CCR1_INTERVAL; // Add Offset to TBCCR2
          }
          else
          {
               TB1CCTL1 &= ~CCIE;          // Disable Pause timer
               timerb1r1_state = NOTIME;   // Set pause state to no time
               pause_count = 0;            // Set pause counter to 0
           }
          break;
     case HALF_SEC:     // 1/2 Second Timer
          if(pause_count < WAIT_HALF_SEC){
                pause_count++;               // increment pause counter
                TB1CCR1 += TB1CCR1_INTERVAL; // Add Offset to TBCCR2
               }
               else
               {
                    TB1CCTL1 &= ~CCIE;          // Disable Pause timer
                    timerb1r1_state = NOTIME;   // Set pause state to no time
                    pause_count = 0;            // Set pause counter to 0
                }
               break;
     case FIFTY_MSEC:    // 50 ms Timer
          if(pause_count < WAIT_50MS){
                pause_count++;               // increment pause counter
                TB1CCR1 += TB1CCR1_INTERVAL; // Add Offset to TBCCR2
               }
               else
               {
                    TB1CCTL1 &= ~CCIE;          // Disable Pause timer
                    timerb1r1_state = NOTIME;   // Set pause state to no time
                    pause_count = 0;            // Set pause counter to 0
                }
               break;
     case TEN_SEC:     // 10 Second Timer
         if(pause_count < WAIT_10_SEC){
               pause_count++;                 // increment pause counter
               TB1CCR1 += TB1CCR1_INTERVAL; // Add Offset to TBCCR2
              }
              else
              {
                   TB1CCTL1 &= ~CCIE;          // Disable Pause timer
                   timerb1r1_state = NOTIME;   // Set pause state to no time
                   pause_count = 0;            // Set pause counter to 0
               }
              break;

     case FIVE_SEC:    // 5 Second Timer
              if(pause_count < WAIT_5_SEC){
                    pause_count++;               // increment pause counter
                    TB1CCR1 += TB1CCR1_INTERVAL; // Add Offset to TBCCR2
                   }
                   else
                   {
                        TB1CCTL1 &= ~CCIE;          // Disable Pause timer
                        timerb1r1_state = NOTIME;   // Set pause state to no time
                        pause_count = 0;            // Set pause counter to 0
                    }
                   break;

          default:
              TB1CCR1 += TB1CCR1_INTERVAL; // Add Offset to TBCCR1
              break;
     }

 break;
 case 4: // CCR2 not used
// Add What you need happen in the interrupt ......
//TB1CCR2 += TB1CCR2_INTERVAL; // Add Offset to TBCCR2
 break;
 case 14: // overflow
// Add What you need happen in the interrupt ......
 break;
 default: break;
 }
//------------------------
}








#pragma vector = TIMER_B2_CCR0_VECTOR
__interrupt void TimerB2_CCR0_ISR(void){
//------------------------------------------------------------------------------
// TimerB2 0 Interrupt handler
//----------------------------------------------------------------------------
// Timer for amount of time to move using the time amount given in a command
    if(move_count > 0)
      {
        move_count--;                // Decrement movement time counter
        TB2CCR0 += TB2CCR0_INTERVAL; // Add Offset to TBCCR0
      }
    else
      {
        stop_flag = TRUE;           // Set Stop flag True
        TB2CCTL0 &= ~CCIE;          // Disable Pause timer
      }
//----------------------------------------------------------------------------
}
#pragma vector = TIMER_B2_CCR1_2_OV_VECTOR
__interrupt void TimerB2_CCR1_2_OV_ISR(void){
//----------------------------------------------------------------------------
// TimerB2 1-2, Overflow Interrupt Vector (TBIV) handler
//----------------------------------------------------------------------------
 switch(__even_in_range(TB2IV,14)){
 case 0: break; // No interrupt
 case 2:
 // Ping Google Every 30 Seconds
 if(ping_count >= THIRTY_SEC)
 {
     ping_count = 0;   // Set ping count to 0
     ping = TRUE;      // Set ping flag to true
     P6OUT |= GRN_LED; // Flash Green LED

 }
 else
 {
     ping_count++;     // increment ping counter
 }
 TB2CCR1 += TB2CCR1_INTERVAL; // Add Offset to TBCCR1
 break;
 case 4: // CCR2 not used
// Add What you need happen in the interrupt ......
//TB2CCR2 += TB2CCR2_INTERVAL; // Add Offset to TBCCR2
 break;
 case 14: // overflow
// Add What you need happen in the interrupt ......
 break;
 default: break;
 }
//------------------------
}



