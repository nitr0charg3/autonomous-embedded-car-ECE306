//------------------------------------------------------------------------------
//
//  Description: This file contains the Main Routine - "While" Operating System
//
//  Jack Sterka
//  August 2025
//  Built with Code Composer Version: CCS12.8.0.00007_win64
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
#include  "msp430.h"
#include  <string.h>
#include  "include/functions.h"
#include  "include/LCD.h"
#include  "include/ports.h"
#include  "include/macros.h"

// Function Prototypes
void main(void);
void Init_Conditions(void);
void Display_Process(void);
void Init_LEDs(void);
void Carlson_StateMachine(void);

  // Global Variables
volatile char slow_input_down;
extern char display_line[4][11];
extern char *display[4];
unsigned char display_mode;
extern volatile unsigned char display_changed;
extern volatile unsigned char update_display;
extern volatile unsigned int update_display_count;
extern volatile unsigned int Time_Sequence;
extern volatile unsigned int debounce_count_SW1;
extern volatile unsigned int debounce_count_SW2;
extern volatile unsigned char sw1_debounce;
extern volatile unsigned char sw1_press_count;
extern volatile unsigned char sw2_press_count;
unsigned char on = 0;
extern volatile unsigned int clock_timer;

// hw8
extern unsigned char IOT_Ring_Rx[SMALL_RING_SIZE];
extern volatile unsigned int iot_rx_wr;
extern volatile unsigned int pb_index;
const char hw8_array[] = "NCSU  #1";
const char baud460[]  = " 460,800  ";
const char baud115[]  = " 115,200  ";

// Project 8

extern unsigned char iot_process_buffer[11];
extern unsigned char usb_process;
extern unsigned char iot_process;
extern unsigned char tx_ready;

// Project 9
extern volatile unsigned char stop_flag;
extern volatile unsigned char movement_ready;
extern unsigned char command_queued;
extern unsigned char movement;
// Power on
extern unsigned char powerdone;

unsigned int test_value;
char chosen_direction;
char change;

unsigned int wheel_move;
char forward;

extern unsigned char follow_on;

extern unsigned char display_emitter;

// time globals added project 4
unsigned int Last_Time_Sequence; // a variable to identify Time_Sequence has changed
unsigned int cycle_time;        // is a new time base used to control making shapes
unsigned int time_change;       // is an identifier that a change has occurred
char event;   // stores state machine event




// Switch globals
extern unsigned char sw1_state;    // stores state of switch


//void main(void){
void main(void){
//    WDTCTL = WDTPW | WDTHOLD;   // stop watchdog timer

//------------------------------------------------------------------------------
// Main Program
// This is the main routine for the program. Execution of code starts here.
// The operating system is Back Ground Fore Ground.
//
//------------------------------------------------------------------------------

PM5CTL0 &= ~LOCKLPM5; // Disable the GPIO power-on default high-impedance mode to activate



// Startup Sequence


    Init_Ports();                        // Initialize Ports
    Init_Clocks();                       // Initialize Clock System
    Init_Conditions();                   // Initialize Variables and Initial Conditions
    Init_Timers();                       // Initialize Timers
    Init_ADC();
    Init_Serial();

    while(powerdone == FALSE)    // wait to enter while OS until power-up sequence is complete
    {
        Powerup();
        IOT_Process();
    }

//------------------------------------------------------------------------------
// Beginning of the "While" Operating System
//------------------------------------------------------------------------------
  while(ALWAYS) {                      // "While" operating system

    Display_Process();             // Update Display
    P3OUT ^= TEST_PROBE;           // Change State of TEST_PROBE OFF
    IOT_Process();                 // IOT Function
    Wheels_Process();              // Movement Statemachine
    Blackline();                   // Blackline Statemachine
    Switches_Process();            // Check for switch state change

    if(follow_on)                  // Flag used to activate follow blackline for debugging
    {
        Follow();                  // Follow Blackline Function
    }

    // Motor Safety Check
    if((P6IN & L_FORWARD) && (P6IN & L_REVERSE))
    {
        P6OUT &= ~L_FORWARD;    // Turn off left wheel forward
        P6OUT &= ~L_REVERSE;    // Turn off left wheel reverse
        P1OUT |= RED_LED;       // Turn on RED LED

    }
    if((P6IN & R_FORWARD) && (P6IN & R_REVERSE))
    {
        P6OUT &= ~R_FORWARD;    // Turn off right wheel forward
        P6OUT &= ~R_REVERSE;    // Turn off right wheel reverse
        P1OUT |= RED_LED;       // Turn on RED LED

    }
    if(display_emitter)         // When Flag active display ADC data (Active during calibration)
    {
        Emitter_Display();      // Display ADC Readings
    }


//------------------------------------------------------------------------------
  }
}
// end of main






