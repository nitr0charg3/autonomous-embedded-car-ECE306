//------------------------------------------------------------------------------
//
//  Description: Contains various Statemachines used to perform various functions
//
//  Jack Sterka
//  10/5/2025
//  Built with Code Composer Version: CCS12.8.0.00007_win64
//
//------------------------------------------------------------------------------

#include  "msp430.h"
#include  <string.h>
#include  "include/functions.h"
#include  "include/LCD.h"
#include  "include/ports.h"
#include  "include/macros.h"

// globals
volatile char slow_input_down;
extern char display_line[4][11];
extern char *display[4];
extern volatile unsigned char display_changed;
extern volatile unsigned char update_display;
extern volatile unsigned int update_display_count;
volatile unsigned int Time_Sequence;
// volatile char one_time;
unsigned char sterka_state;
extern volatile unsigned int tick_count;
extern unsigned int ADC_Left_Detect;
extern unsigned int ADC_Right_Detect;
extern unsigned int ADC_Left_Detect_prev;
extern unsigned int ADC_Right_Detect_prev;
unsigned char blackline_state;
extern volatile unsigned char timerb1r1_state;
extern unsigned char on;
extern unsigned int ambient;
extern unsigned int black;
extern unsigned int white;
extern unsigned int gray;
extern unsigned int black_gray;
extern unsigned int gray_white;
extern unsigned char previous_move;
extern volatile unsigned int clock_timer;
extern const char baud115[];
extern const char baud460[];
unsigned char p8_state = 0;
extern unsigned char process_buffer[32];
extern unsigned char done;
int i;
extern char clear[32];
extern unsigned char rx_done;
extern unsigned char tx_ready;
unsigned char IOT_Tx[32];
unsigned char powerdone  = FALSE;
extern volatile unsigned int startup_count;
extern volatile unsigned char movement_ready;

extern volatile unsigned char stop_flag;


//------------------------------------------------------------------------------
// Name: Blackline
//
// Description: Statemachine that performs the tasks for course 8 blackline detection
//
//------------------------------------------------------------------------------
void Blackline(void){

    switch(blackline_state){

    case PAUSE1:           // Pause for 1 second
        strcpy(display_line[0], " BL Start  ");
        strcpy(display_line[1], "           ");
        strcpy(display_line[2], "           ");
        strcpy(display_line[3], "           ");
        display_changed = TRUE;
        if(timerb1r1_state == NOTIME)
                {
                blackline_state = FIND_WHITE;
                }
        break;
    case FIND_WHITE:      // Move Foward, Wait to detect black until White is found
        if((ADC_Left_Detect > white) && (ADC_Right_Detect > white)){   // If not on White
            Forward_Straight();   // Go straight
        }
        if((ADC_Left_Detect <= (white + 100)) && (ADC_Right_Detect <= (white + 100))){ // If on White
            Stop_Wheels();                  // Stop
            blackline_state = FIND_BLACK;   // Move to next state
        }
        break;
    case FIND_BLACK:     // Move Foward until black is found
            if((ADC_Left_Detect < black) && (ADC_Right_Detect < black)){  // If not on Black
                Forward_Straight();
            }
            if((ADC_Left_Detect >= (black - 100)) && (ADC_Right_Detect >= (black - 100))){  // If on Black
                Stop_Wheels();                      // Stop
                blackline_state = BLACKFOUND;       // Move to next state
                timerb1r1_state = FIFTY_MSEC;       // Set timer state
                Start_Pause_Timer();                // Start timer
                Reverse_Straight();                 // Electronic Braking
            }
            break;
    case BLACKFOUND:     // Black has been found, Stop wheels
        if(timerb1r1_state == NOTIME)        // Once braking done
           {
            Stop_Wheels();                           // Stop
            blackline_state = PAUSE2;                // Move to next state
            timerb1r1_state = TEN_SEC;               // Set timer state
            strcpy(display_line[0], "Intercept ");   // Change display line 1
            display_changed = TRUE;                  // Set flag that display has changed
            Start_Pause_Timer();                     // Start timer
           }
        break;
    case PAUSE2:        // Wait 10 seconds
        if(timerb1r1_state == NOTIME)        // Once pause done
        {
        blackline_state = TURN;                 // Move to next state
        strcpy(display_line[0], " BL Turn  ");  // Change display line 1
        display_changed = TRUE;                 // Set flag that display has changed
        timerb1r1_state = HALF_SEC;             // Set timer state
        Start_Pause_Timer();                    // Start timer

        }
        break;
    case TURN:         // Turn to get on line
        Turn_Left();   // Turn Left
        if((timerb1r1_state == NOTIME) && ((ADC_Left_Detect >= (black - 100)) && (ADC_Right_Detect >= (black - 100)))) // If both detectors on black
        {
            Stop_Wheels();                     // Stop
            timerb1r1_state = TEN_SEC;         // Set timer state
            Start_Pause_Timer();               // Start timer
            blackline_state = PAUSE3;          // Move to next state
        }
        break;
    case PAUSE3:       // Wait 10 seconds
        if(timerb1r1_state == NOTIME)                  // Once pause done
        {
            blackline_state = FOLLOW_LINE;             // Move to next state
            timerb1r1_state = TEN_SEC;                 // Set timer state
            Start_Pause_Timer();                       // Start timer
            strcpy(display_line[0], " BL Travel ");    // Change display line 1
            display_changed = TRUE;                    // Set flag that display has changed
        }
        break;
    case FOLLOW_LINE:  // Follow Black Line
        Follow();                                       // Follow Black Line
        if(timerb1r1_state == NOTIME)                   // After 10 seconds
            {
            timerb1r1_state = TEN_SEC;                  // Set timer state
            strcpy(display_line[0], " BL CIRCLE ");     // Change display line 1
            display_changed = TRUE;                     // Set flag that display has changed
            Start_Pause_Timer();                        // Start timer
            Stop_Wheels();                              // Stop
            blackline_state = PAUSE4;                   // Move to next state
            }
        break;
    case PAUSE4:       // Wait 10 seconds
        if(timerb1r1_state == NOTIME)                  // Once pause done
        {
            blackline_state = FOLLOW_CIRCLE;           // Move to next state
        }
        break;
    case FOLLOW_CIRCLE:  // Follow Black Line
        Follow();                                       // Follow Black Line

        if(stop_flag)                                   // If stop command issued
        {
            strcpy(display_line[0], " BL EXIT  ");      // Change display line 1
            display_changed = TRUE;                     // Set flag that display has changed
            Stop_Wheels();                              // Stop
            timerb1r1_state = TEN_SEC;                  // Set timer state
            Start_Pause_Timer();                        // Start timer
            blackline_state = PAUSE5;                   // Move to next state
        }
    break;
    case PAUSE5:     // Wait 10 seconds
        if(timerb1r1_state == NOTIME)                // Once pause done
        {

            timerb1r1_state = THREE_SEC;             // Set timer state
            Start_Pause_Timer();                     // Start timer
            blackline_state = LEAVE;                 // Move to next state
        }
        break;
    case LEAVE:   // Leave the Circle

        Forward_Straight();                        // Move Forward
        if(timerb1r1_state == NOTIME)              // After 3 seconds
        {
            Stop_Wheels();                         // Stop
            blackline_state = FINISH;              // Move to next state

        }
        break;
    case FINISH:    // Display Finished
        strcpy(display_line[0], " BL STOP  ");    // Change display line 1
        display_changed = TRUE;                   // Set flag that display has changed
        break;
    default:
        break;
    }

}

//------------------------------------------------------------------------------
// Name: Powerup
//
// Description: Statemachine to power up sections of the car gradually over time
//
//------------------------------------------------------------------------------
void Powerup(void){
    switch(startup_count){

    case 3:    // Display Start
        Init_LCD();                          // Initialize LCD
        break;
    case 6:    // IOT
        Init_IOT();                          // Turn on IOT
        break;
    case 9:    // DAC
        Init_DAC();                           // Turn on DAC
        break;
    case 12:   // BACKLITE
        // LCD_BACKLITE_DIMING = PERCENT_50; // P6.5 LCD_BACKLITE On Dimming percent
        powerdone = TRUE;
        break;

    }
}

