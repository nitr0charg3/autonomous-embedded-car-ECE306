//------------------------------------------------------------------------------
//
//  Description: Contains the definitions of macros
//
//  Jack Sterka
//  9/12/2025
//  Built with Code Composer Version: CCS12.8.0.00007_win64
//
//------------------------------------------------------------------------------



#define ALWAYS                  (1)
#define RESET_STATE             (0)
#define RED_LED              (0x01) // RED LED 0
#define GRN_LED              (0x40) // GREEN LED 1
#define TEST_PROBE           (0x01) // 0 TEST PROBE
#define TRUE                 (0x01) // TRUE
#define FALSE                   (0)
#define ON                      (1)
#define OFF                     (0)

// MOTION STATES ======================================================================
#define NONE ('N')
#define STRAIGHT ('L')
#define CIRCLE ('C')
#define FIGURE8 ('F')
#define TRIANGLE ('T')
#define WAIT ('W')
#define START ('S')
#define RUN ('R')
#define END ('E')
#define WAITING2START (100)

// Wheels Process
#define IDLE (0)
#define Configure_Wheel_Speeds (1)
#define Move (2)
#define STOP (3)

// Straight
#define WHEEL_COUNT_TIME_STRAIGHT (20)
#define RIGHT_COUNT_TIME_STRAIGHT (12)
#define LEFT_COUNT_TIME_STRAIGHT (8)
#define TRAVEL_DISTANCE_STRAIGHT (8)
// Circle
#define WHEEL_COUNT_TIME_CIRCLE (22)
#define RIGHT_COUNT_TIME_CIRCLE (15)
#define LEFT_COUNT_TIME_CIRCLE (4)
#define TRAVEL_DISTANCE_CIRCLE (80)
// Figure 8
#define WHEEL_COUNT_TIME_FIGURE8 (20)
#define RIGHT_COUNT_TIME_FIGURE8_PT1  (18)
#define LEFT_COUNT_TIME_FIGURE8_PT1 (2)
#define RIGHT_COUNT_TIME_FIGURE8_PT2  (3)
#define LEFT_COUNT_TIME_FIGURE8_PT2 (13)
#define TRAVEL_DISTANCE_FIGURE8_PT1 (20)
#define TRAVEL_DISTANCE_FIGURE8_PT2 (14)
// Triangle
#define LEFT_COUNT_TIME_TURN (2)
#define RIGHT_COUNT_TIME_TURN  (1)
#define TRAVEL_DISTANCE_TURN (12)
#define WHEEL_COUNT_TIME_TURN (25)


// SWITCH STATES
#define PRESSED (1)
#define RELEASED (0)
#define DEBOUNCE_ON (0)
#define DEBOUNCE_OFF (1)
#define DEBOUNCE_TIME (10000)
#define DEBOUNCE_RESTART (0)
#define NOT_OKAY (0)
#define OKAY (1)
#define DEBOUNCE_TIME_SW1 (100)    // 10 msec * 100 = 1000 msec
#define DEBOUNCE_TIME_SW2 (100)    // 10 msec * 100 = 1000 msec

// Ports
#define P4PUD (P4OUT)
#define P2PUD (P2OUT)
#define USE_GPIO (0x00)
#define USE_SMCLK (0x01)

// Timers

#define TB0CCR0_INTERVAL (25000)  // 8,000,000 / 8 / 8 / (1 / 200msec)
#define TB0CCR1_INTERVAL (1250) // 8,000,000 / 8 / 8 / (1 / 10msec)
#define TB0CCR2_INTERVAL (1250) // 8,000,000 / 8 / 8 / (1 / 10msec)
// #define TB0CCR2_INTERVAL (625)    // 8,000,000 / 8 / 8 / (1 / 5msec)
#define TB1CCR0_INTERVAL (1250) // 8,000,000 / 8 / 8 / (1 / 10msec)
#define TB1CCR1_INTERVAL (1250)  // 8,000,000 / 8 / 8 / (1 / 10msec)
#define TB1CCR2_INTERVAL (25000)  // 8,000,000 / 8 / 8 / (1 / 200msec)
#define TB2CCR0_INTERVAL (12500)  // 8,000,000 / 8 / 8 / (1 / 100msec)
#define TB2CCR1_INTERVAL (25000)  // 8,000,000 / 8 / 8 / (1 / 200msec)
#define EIGHT_MS (1000) // 8,000,000 / 8 / 8 / (1 / 8msec)
#define TWO_MS (250) // 8,000,000 / 8 / 8 / (1 / 2msec)

#define TIMER_B0_CCR0_VECTOR TIMER0_B0_VECTOR
#define TIMER_B0_CCR1_2_OV_VECTOR TIMER0_B1_VECTOR
#define TIMER_B1_CCR0_VECTOR TIMER1_B0_VECTOR
#define TIMER_B1_CCR1_2_OV_VECTOR TIMER1_B1_VECTOR
#define TIMER_B2_CCR0_VECTOR TIMER2_B0_VECTOR
#define TIMER_B2_CCR1_2_OV_VECTOR TIMER2_B1_VECTOR
#define TIMER_B3_CCR0_VECTOR TIMER3_B0_VECTOR
#define TIMER_B3_CCR1_2_OV_VECTOR TIMER3_B1_VECTOR


// PWM
#define PWM_PERIOD (TB3CCR0)
#define LEFT_FORWARD_SPEED (TB3CCR1)
#define RIGHT_FORWARD_SPEED (TB3CCR2)
#define LEFT_REVERSE_SPEED (TB3CCR3)
#define RIGHT_REVERSE_SPEED (TB3CCR4)
#define LCD_BACKLITE_DIMING (TB3CCR5)
#define WHEEL_PERIOD (50005)
#define MAX_SPEED (50000)
#define WHEEL_OFF (0)
#define SLOW_RIGHT (10000)
#define SLOW_LEFT (10000)
#define SLOW_TURN_RIGHT (10000)
#define SLOW_TURN_LEFT (10000)
#define SLOWEST_RIGHT (6000)
#define SLOWEST_LEFT (6000)
#define NORMAL_RIGHT (35000)
#define NORMAL_LEFT (22500)
#define PERCENT_100 (50000)
#define PERCENT_80 (45000)
#define PERCENT_50 (25000)
#define TURN_CLOCK_RIGHT (11000)
#define TURN_CLOCK_LEFT (7000)
#define LEFT_SMALL_ADJUST (25)
#define RIGHT_SMALL_ADJUST (100)
#define ADJUST (300)
#define LEFT_LARGE_ADJUST (2000)
#define RIGHT_LARGE_ADJUST (2000)
#define RIGHT_ADJUST ('R')
#define LEFT_ADJUST ('L')
#define BRAKE (4000)

// Wheel Macros AFTER DAC CASTER
#define FAST_RIGHT (35000)
#define FAST_LEFT (30000)
#define REVERSE_RIGHT (30000)
#define REVERSE_LEFT (38000)
//#define FAST_LEFT (23000)   // 23000 was best

// ADC
#define BLACK_LINE (500)
#define WHITE (200)
#define BLACK (300)
#define CIRCLELINE (500)

// BlackLine STATE MACHINE
#define PAUSE1 (1)
#define FIND_WHITE (2)
#define FIND_BLACK (3)
#define BLACKFOUND (4)
#define PAUSE2 (5)
#define TURN (6)
#define PAUSE3 (7)
#define FOLLOW_LINE (8)
#define PAUSE4 (9)
#define FOLLOW_CIRCLE (10)
#define PAUSE5 (11)
#define LEAVE (12)
#define FINISH (13)


#define WAIT_5_SEC (500)
#define WAIT_3_SEC (300)
#define WAIT_10_SEC (1000)
#define WAIT_1HALF_SEC (115)
#define WAIT_1_SEC (100)
#define WAIT_HALF_SEC (50)
#define WAIT_50MS (5)
#define DONE (1)
#define NOTDONE (0)
#define ONE_SEC (1)
#define THREE_SEC (2)
#define HALF_SEC (3)
#define FIFTY_MSEC (4)
#define ONEHALF_SEC (5)
#define TEN_SEC (6)
#define FIVE_SEC (7)
#define NOTIME (0)
#define THIRTY_SEC (150)

// Serial
#define BEGINNING (0)
#define SMALL_RING_SIZE (16)
#define LARGE_RING_SIZE (24)
#define MAX_QUEUE (10)

// P8
#define WAITING (0)
#define RECEIVED (1)
#define PROCESS (2)
#define READY (3)
#define TRANSMIT (4)
#define LOAD (2)


// DISPLAY
#define LINE_LENGTH (10)

// P9
#define SECURITY_PIN (1204)


// Movement State Machine
#define FORWARD ('F')
#define REVERSE ('B')
#define RIGHT ('R')
#define LEFT ('L')


// DAC
#define DAC_Begin (2725) // 2v
#define DAC_Limit (1500) // 4.02v
#define DAC_Adjust (1505) // 4.00v

//Alternates
//#define DAC_Limit (1500) // 4.02v
//#define DAC_Adjust (1505) // 4.00v
//#define DAC_Limit (1400) // 4.29v
//#define DAC_Adjust (1405) // 4.32v
//#define DAC_Limit (1300) // 4.66v
//#define DAC_Adjust (1300) // 4.66v
//#define DAC_Limit (1200) // 4.98v
//#define DAC_Adjust (1190) // 5.00v
//#define DAC_Limit (1000) // 5.61v
//#define DAC_Adjust (1033) // 5.50v
// #define DAC_Limit (850) // 6.08v
// #define DAC_Adjust (875) // 6.00v
//#define DAC_Limit (715) // 6.5v
//#define DAC_Adjust (712) // 6.5v
