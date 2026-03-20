//------------------------------------------------------------------------------
//
//  Description: Contains Movements Functions
//
//  Jack Sterka
//  9/22/2025
//  Built with Code Composer Version: CCS12.8.0.00007_win64
//
//------------------------------------------------------------------------------

#include  "msp430.h"
#include  <string.h>
#include  "include/functions.h"
#include  "include/LCD.h"
#include  "include/ports.h"
#include  "include/macros.h"

extern unsigned int ADC_Left_Detect;
extern unsigned int ADC_Right_Detect;
extern unsigned int ambient;
extern unsigned int black;
extern unsigned int white;
extern unsigned int gray;
extern unsigned int black_gray;
extern unsigned int gray_white;
unsigned char previous_move;
extern volatile unsigned int cycles;
extern unsigned int black_left;
extern unsigned int black_right;
extern unsigned int white_left;
extern unsigned int white_right;
extern unsigned int gray_left;
extern unsigned int gray_right;


long right_speed = SLOW_RIGHT;
long left_speed = SLOW_LEFT;
// Follow Globals
extern volatile unsigned char ADC_state;
unsigned char last_adjust = 0;
int previous_adjust = 0;
int previous_error = 0;
int previous_derivative = 0;
unsigned char offline = FALSE; // off line flag
unsigned char off_count = 0;

// Wheels_Process globals
unsigned char movement = 0;
unsigned char wheel_state = 0;
unsigned int move_time;
unsigned char movement_ready = FALSE;
extern volatile unsigned char stop_flag;
extern volatile unsigned char timerb1r1_state;


extern unsigned int left_offset;
extern unsigned int right_offset;

//------------------------------------------------------------------------------
// Name: Wheels_Process
//
// Description: Statemachine For Forward, Reverse, Right and Left movements
//------------------------------------------------------------------------------
void Wheels_Process(void){
//------------------------------------------------------
 switch(wheel_state){
 case IDLE: // IDLE
     Dequeue_Command(&movement, &move_time);   // Dequeue current movement command
     if(movement_ready){                       // If movement flag is high
         wheel_state = Configure_Wheel_Speeds;  // move to next state
     }
 break;
 case Configure_Wheel_Speeds: // Configure Movement
 if(movement == 'F') // Forward
 {
     Forward_Straight();                    // Move Forward

 }
 else if(movement == 'B') // Reverse
 {
     Reverse_Straight();                    // Move Reverse
 }
 else if(movement == 'R') // Turn Right
 {
     Turn_Right();                          // Move Right
 }
 else if(movement == 'L') // Turn Left
 {
     Turn_Left();                           // Move Left
 }
 Start_Move_Timer(move_time);                 // Start movement timer
 wheel_state = Move;                          // move to next state
 break;
 case Move: // Move until stop
     if(stop_flag){                   // If Stop flag is active
         wheel_state = STOP;          // move to next state
     }

 break;
 case STOP: // Stop
     Stop_Wheels();                  // Stop
     timerb1r1_state = FIFTY_MSEC;   // Safety pause
     Start_Pause_Timer();            // Start pause timer
     wheel_state = WAIT;             // move to next state
     break;
 case WAIT:  // Wait 50ms to perform next movement
     if(timerb1r1_state == NOTIME)    // Once pause is finished
     {
         stop_flag = 0;              // reset stop flag
         movement_ready = 0;         // reset movement flag
         wheel_state = IDLE;         // Move to Idle State
     }
 break;
default: break;
 }
}
//------------------------------------------------------



void Stop_Wheels(void) // Turn off all motors
{
    LEFT_FORWARD_SPEED = WHEEL_OFF; // P6.1 Left Forward OFF
    RIGHT_FORWARD_SPEED = WHEEL_OFF; // P6.2 Right Forward OFF
    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Left Reverse OFF
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Right Reverse OFF
}

void Forward_Straight() // Move Straight Forward
{
    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Left Reverse OFF
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Right Reverse OFF
    LEFT_FORWARD_SPEED = FAST_LEFT; // P6.1 Left Forward PWM
    RIGHT_FORWARD_SPEED = FAST_RIGHT; // P6.2 Right Forward PWM
}

void Reverse_Straight() // Move Straight Reverse
{
    LEFT_REVERSE_SPEED = REVERSE_LEFT; // P6.3 Left Reverse PWM
    RIGHT_REVERSE_SPEED = REVERSE_RIGHT; // P6.4 Right Reverse PWM
    LEFT_FORWARD_SPEED = WHEEL_OFF; // P6.1 Left Forward OFF
    RIGHT_FORWARD_SPEED = WHEEL_OFF; // P6.2 Right Forward OFF
}

void Forward_Follow() // Forward Variable based movement for black line following
{
    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Left Reverse OFF
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Right Reverse OFF
    LEFT_FORWARD_SPEED = left_speed; // P6.1 Left Forward PWM (uses variable changed based on ADC)
    RIGHT_FORWARD_SPEED = right_speed; // P6.2 Right Forward PWM (uses variable changed based on ADC)
}


void Turn_Right() // Turn Right
{


    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Left Reverse OFF
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Right Reverse OFF
    LEFT_FORWARD_SPEED = SLOW_TURN_LEFT; // P6.1 Left Forward PWM
    RIGHT_FORWARD_SPEED = WHEEL_OFF; // P6.2 Right Forward OFF
}

void Turn_Left() // Turn Left
{
    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Left Reverse OFF
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Right Reverse OFF
    LEFT_FORWARD_SPEED = WHEEL_OFF; // P6.1 Left Forward OFF
    RIGHT_FORWARD_SPEED = SLOW_TURN_RIGHT; // P6.2 Right Forward PWM

}
void Forward_Slow(void) // Move Straight Forward Slowly
{
    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Left Reverse OFF
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Right Reverse OFF
    LEFT_FORWARD_SPEED = SLOWEST_LEFT; // P6.1 Left Forward OFF
    RIGHT_FORWARD_SPEED = SLOWEST_RIGHT; // P6.2 Right Forward PWM

}


void Turn_Clockwise(void) // Turn Clockwise
{
    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Left Reverse OFF
    RIGHT_FORWARD_SPEED = WHEEL_OFF; // P6.2 Right Forward OFF
    RIGHT_REVERSE_SPEED = TURN_CLOCK_RIGHT; // P6.4 Right Reverse PWM
    LEFT_FORWARD_SPEED = TURN_CLOCK_LEFT; // P6.1 Left Forward PWM
}


void Adjust_Right(void){  // Turn Right to find black line again

    LEFT_FORWARD_SPEED = SLOWEST_LEFT + LEFT_LARGE_ADJUST;
    RIGHT_FORWARD_SPEED = WHEEL_OFF;
}

void Adjust_Left(void){  // Turn Left to find black line again

    LEFT_FORWARD_SPEED = WHEEL_OFF;
    RIGHT_FORWARD_SPEED = SLOWEST_RIGHT + RIGHT_LARGE_ADJUST;
}

//------------------------------------------------------------------------------
// Name: Follow
//
// Description: Follows a black line using
//              PD controller with bang-bang if it leaves the circle
//              P = Proportional Controller
//                  Changes motors based on how far they drift from black line by comparing left and right values
//                  adjustment = (RightADC - LeftADC) * Kp     (Kp constant adjustment value)
//              D = Derivative controller
//                  Adjusts motors based on previous error values to avoid over correction and back and forth oscillation
//                  adjustment = derivative * Kd                (Kd constant adjustment value, Derivative computed by error - previous error with filtering)
//              Bang Bang = Worst case option if the line is lost
//                  Turns until line is found again the PD is activated once more
//------------------------------------------------------------------------------
//
void Follow(void){
    const int filter = 150;   // Filters out low error values in the derivative
    if(ADC_state)
    {
        // Calculate P and D and make adjustment
        int error = (ADC_Right_Detect + right_offset) - (ADC_Left_Detect + left_offset);           // Calculate Error between left and right motors
        int adjust_p = error * 25;                                                                 // Calculate P adjustment
        int raw_derivative = error - previous_error;                                               // Calculate derivative before filtering
        int derivative = (filter * previous_derivative + (1024 - filter) * raw_derivative) >> 10;  // Calculate add filtering to derivative
        int adjust_d = derivative * 12;                                                            // Calculate D adjustment
        int adjust = adjust_p + adjust_d;                                                          // combine P + D adjustment
        previous_error = error;                                                                    // Save error for previous error next call
        previous_derivative = derivative;                                                          // Save derivative for previous derivative next call
        // Worst Case BANG-BANG (off the line)
        if((ADC_Right_Detect < (white + 10))&&(ADC_Left_Detect < (white + 10)))     // If both Detectors detect White
        {
            offline = TRUE;        // Set state to offline
        }
        if((ADC_Left_Detect >= (black - 100)) && (ADC_Right_Detect >= (black - 100)))  // If both Detectors detect black
        {
            offline = FALSE;      // Set state to back on line
        }
        if(offline)               // If state is offline
        {
            if(last_adjust == RIGHT)   // If last movement was turn right
            {
                Adjust_Left();             // Turn Left

            }
            else if (last_adjust == LEFT)   // If last movement was turn left
            {
                Adjust_Right();           // Turn Right

            }
            else
            {
                Adjust_Left();           // Turn Left
            }
        }

        // On Black Line add adjustment to PWM
        else if (offline == FALSE)   // If on the line
        {
            if (error > 0)        // If turning right
            {
                last_adjust = RIGHT;  // Set last adjustment to right
            }
            else if (error < 0)   // If turning left
            {
                last_adjust = LEFT;  // Set last adjustment to left
            }
            left_speed = SLOW_LEFT - adjust;               // change left_speed using adjustment
            right_speed = SLOW_RIGHT + adjust;             // change right_speed using adjustment
            // Speed Clamps
            if(left_speed > MAX_SPEED)
            {
                left_speed = MAX_SPEED;
            }
            else if(left_speed < WHEEL_OFF)
            {
                left_speed = WHEEL_OFF;
            }
            if(right_speed > MAX_SPEED)
            {
                right_speed = MAX_SPEED;
            }
            else if(right_speed < WHEEL_OFF)
            {
                right_speed = WHEEL_OFF;
            }
            Forward_Follow();         // Run Forawrd_Follow function with updated motor values
        }


    }


}





