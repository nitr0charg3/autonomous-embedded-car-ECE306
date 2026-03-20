//------------------------------------------------------------------------------
//
//  Description: Contains functions that perform the tasks when pressing switches
//
//  Jack Sterka
//  9/25/2025
//  Built with Code Composer Version: CCS12.8.0.00007_win64
//
//------------------------------------------------------------------------------

#include  "msp430.h"
#include  "include/functions.h"
#include  "include/macros.h"
#include  "include/ports.h"
#include  "include/LCD.h"
#include  <string.h>


// globals
extern char event;   // stores state machine event
extern volatile unsigned char display_changed;
extern volatile unsigned char update_display;
extern char display_line[4][11];
extern char *display[4];
unsigned char display_mode;

extern unsigned char ip_address[16];


extern volatile unsigned char switch_states;

extern unsigned int ADC_Thumb_Detect;
extern unsigned int ADC_Left_Detect;
extern unsigned int ADC_Right_Detect;
unsigned int blackorwhite;
extern unsigned char p6_state;
extern volatile unsigned char timerb1r1_state;
extern volatile unsigned char sw1_press;
extern volatile unsigned char sw2_press;
unsigned char onetime = 1;
unsigned int ambient;
unsigned int white;
unsigned int black;
unsigned int black_left;
unsigned int black_right;
unsigned int white_left;
unsigned int white_right;
unsigned int gray_left;
unsigned int gray_right;
unsigned int gray;
unsigned int black_gray;
unsigned int gray_white;
extern volatile unsigned char sw1_position;
extern volatile unsigned char sw2_position;
extern unsigned char p8_state;
unsigned char follow_on = 0;

unsigned char display_emitter = FALSE;

unsigned int left_offset = 0;
unsigned int right_offset = 0;

//------------------------------------------------------------------------------
// Name: Switches_Process
//
// Description: Calls individual switch process functions
//------------------------------------------------------------------------------
void Switches_Process(void){

 Switch1_Process();  // Calls process function for switch1
 Switch2_Process();  // Calls process function for switch2
}
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Name: Switch1_Process
//
// Description: Performs actions when Switch 1 is pressed
//              For Project 10: Not used
//------------------------------------------------------------------------------
void Switch1_Process(void){
//------------------------------------------------------------------------------
// Switch 1
//------------------------------------------------------------------------------
    if(switch_states & SW1)
    {
        switch_states &= ~SW1;
        //Switch functionality
        // Switch 1 Behavior
        switch(sw1_position)
        {
            case PRESSED:
                USCI_A0_transmit();
                p8_state = TRANSMIT;
                sw1_position = RELEASED;
                break;
            case RELEASED:
                break;
            default:
                break;
        }
    }

}

//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Name: Switch2_Process
//
// Description: Performs actions when Switch 2 is pressed
//              For Project 10: performs ADC Calibration
//------------------------------------------------------------------------------
void Switch2_Process(void){
    if(switch_states & SW2)
        {
            switch_states &= ~SW2;
            // Switch 2 Behavior:
                switch(sw2_press)
                {
                    case 0:
                        break;
                    case 1:        // Turn on IR LED and displays ADC values
                        display_emitter = TRUE;  //
                        P2OUT |= IR_LED; // IR LED ON
                        break;
                    case 2:               // Get Black Values and find difference between left and right
                        black_left = ADC_Left_Detect;
                        black_right = ADC_Right_Detect;
                        if(black_left < black_right){
                            left_offset = black_right - black_left;
                        }
                        else if(black_right < black_left)
                        {
                            right_offset = black_left - black_right;
                        }
                        black = ((ADC_Left_Detect + ADC_Right_Detect)/2) - 50;
                        strcpy(display_line[0], "BLACK:");
                        HEXtoBCD(black);
                        adc_line(1,6);
                        display_changed = TRUE;
                        sw2_press = 0;
                        break;
                    case 3:                     // Get White Values and find difference between left and right
                        white_left = ADC_Left_Detect;
                        white_right = ADC_Right_Detect;
                        white = ((white_left + white_right)/2) + 100;
                        strcpy(display_line[1], "WHITE:");
                        strcpy(display_line[0], "BLACK:");
                        strcpy(display_line[2], "          ");
                        strcpy(display_line[3], "          ");
                        HEXtoBCD(white);
                        adc_line(2,6);
                        HEXtoBCD(black);
                        adc_line(1,6);
                        gray_left = (black + white)/2;
                        display_changed = TRUE;
                        sw2_press = 0;
                        display_emitter = FALSE;
                        P2OUT &= ~IR_LED; // IR LED OFF
                        break;
                    case 4:                    // Display that system is ready to perform course
                        strcpy(display_line[0], " WAITING  ");
                        strcpy(display_line[1], "FOR INPUT ");
                        strncpy(display_line[2], ip_address, LINE_LENGTH);
                        display_line[2][LINE_LENGTH] = '\0'; // terminate manually
                        strncpy(display_line[3], ip_address + LINE_LENGTH, LINE_LENGTH);
                        display_line[3][LINE_LENGTH] = '\0'; // terminate manually
                        display_changed = TRUE;
                        sw2_press = 0;
                        break;
                    default:
                        break;
                }
        }
}
//------------------------------------------------------------------------------



