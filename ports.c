//------------------------------------------------------------------------------
//
//  Description: Port initializations
//
//  Jack Sterka
//  9/11/2025
//  Built with Code Composer Version: CCS12.8.0.00007_win64
//
//------------------------------------------------------------------------------
#include  "msp430.h"
#include  <string.h>
#include  "include/functions.h"
#include  "include/LCD.h"
#include  "include/ports.h"
#include  "include/macros.h"


void Init_Port1(void){ // This function will initialize all pins in port 1
//------------------------------------------------------------------------------
 P1OUT = 0x00;                          // P1 set Low
 P1DIR = 0x00;                          // Set P1 direction to output

 P1SEL0 &= ~RED_LED;                    // RED_LED GPIO operation
 P1SEL1 &= ~RED_LED;                    // RED_LED GPIO operation
 P1OUT &= ~RED_LED;                     // Initial Value = Low / Off
 P1DIR |= RED_LED;                      // Direction = output

 P1SEL0 |= A1_SEEED;                    // A1_SEEED A1 (ADC) operation
 P1SEL1 |= A1_SEEED;                    // A1_SEEED A1 (ADC) operation

 P1SEL0 |= V_DETECT_L;                    // V_DETECT_L A2 (ADC) operation
 P1SEL1 |= V_DETECT_L;                    // V_DETECT_L A2 (ADC) operation

 P1SEL0 |= V_DETECT_R;                    // V_DETECT_R A3 (ADC) operation
 P1SEL1 |= V_DETECT_R;                    // V_DETECT_R A3 (ADC) operation

 P1SEL0 |= A4_SEEED;                    // A4_SEEED A4 (ADC) operation
 P1SEL1 |= A4_SEEED;                    // A4_SEEED A4 (ADC) operation

 P1SEL0 |= V_THUMB;                    // V_THUMB A5 (ADC) operation
 P1SEL1 |= V_THUMB;                    // V_THUMB A5 (ADC) operation

 P1SEL0 |= UCA0RXD;                     // UCA0RXD UART operation
 P1SEL1 &= ~UCA0RXD;                    // UCA0RXD UART operation

 P1SEL0 |= UCA0TXD;                     // UCA0TXD UART operation
 P1SEL1 &= ~UCA0TXD;                    // UCA0TXD UART operation
 //------------------------------------------------------------------------------
}

void Init_Port2(void){ // Configure Port 2
//------------------------------------------------------------------------------
 P2OUT = 0x00; // P2 set Low
 P2DIR = 0x00; // Set P2 direction to output

 P2SEL0 &= ~SLOW_CLK; // SLOW_CLK GPIO operation
 P2SEL1 &= ~SLOW_CLK; // SLOW_CLK GPIO operation
 P2OUT &= ~SLOW_CLK; // Initial Value = Low / Off
 P2DIR |= SLOW_CLK; // Direction = output

 P2SEL0 &= ~CHECK_BAT; // CHECK_BAT GPIO operation
 P2SEL1 &= ~CHECK_BAT; // CHECK_BAT GPIO operation
 P2OUT &= ~CHECK_BAT; // Initial Value = Low / Off
 P2DIR |= CHECK_BAT; // Direction = output

 P2SEL0 &= ~IR_LED; // P2_2 GPIO operation
 P2SEL1 &= ~IR_LED; // P2_2 GPIO operation
 P2OUT &= ~IR_LED; // Initial Value = Low / Off
 P2DIR |= IR_LED; // Direction = output

 P2SEL0 &= ~SW2; // SW2 Operation
 P2SEL1 &= ~SW2; // SW2 Operation
 P2PUD |= SW2; // Configure pullup resistor
 P2DIR &= ~SW2; // Direction = input
 P2REN |= SW2; // Enable pullup resistor
 P2IES |= SW2;  // SW2 Hi/Lo edge interrupt
 P2IFG &= ~SW2;  // IFG SW1 cleared
 P2IE |= SW2;    // SW1 interrupt Enabled

 P2SEL0 &= ~IOT_RUN_CPU; // IOT_RUN_CPU GPIO operation
 P2SEL1 &= ~IOT_RUN_CPU; // IOT_RUN_CPU GPIO operation
 P2OUT &= ~IOT_RUN_CPU; // Initial Value = Low / Off
 P2DIR |= IOT_RUN_CPU; // Direction = output

 P2SEL0 &= ~DAC_ENB; // DAC_ENB GPIO operation
 P2SEL1 &= ~DAC_ENB; // DAC_ENB GPIO operation
 P2OUT &= ~DAC_ENB; // Initial Value = Low / Off
 P2DIR |= DAC_ENB; // Direction = output

 P2SEL0 &= ~LFXOUT; // LFXOUT Clock operation
 P2SEL1 |= LFXOUT; // LFXOUT Clock operation
 P2SEL0 &= ~LFXIN; // LFXIN Clock operation
 P2SEL1 |= LFXIN; // LFXIN Clock operation
 //------------------------------------------------------------------------------
}

void Init_Port3(unsigned char smclk_operation){ // This function will initialize all pins in port 3
//------------------------------------------------------------------------------
 P3OUT = 0x00;                          // P3 set Low
 P3DIR = 0x00;                          // Set P3 direction to output

 P3SEL0 &= ~TEST_PROBE;                 // TEST_PROBE GPIO operation
 P3SEL1 &= ~TEST_PROBE;                 // TEST_PROBE GPIO operation
 P3OUT &= ~TEST_PROBE;                  // Initial Value = Low / Off
 P3DIR &= ~TEST_PROBE;                  // Direction = input

 P3SEL0 &= ~DAC_CTRL_2;                 // DAC_CTRL_2 GPIO operation
 P3SEL1 &= ~DAC_CTRL_2;                 // DAC_CTRL_2 GPIO operation
 P3OUT &= ~DAC_CTRL_2;                  // Initial Value = Low / Off
 P3DIR &= ~DAC_CTRL_2;                  // Direction = input

 P3SEL0 |= OA2N;                        // OA2N OA2- operation
 P3SEL1 |= OA2N;                        // OA2N OA2- operation

 // SMCLK
 switch(smclk_operation)
 {
     case(USE_SMCLK):
         P3SEL0 |= SMCLK_OUT;                  // SMCLK_OUT SMCLK operation
         P3SEL1 &= ~SMCLK_OUT;                   // SMCLK_OUT SMCLK operation
         P3DIR |= SMCLK_OUT;                    // set direction to output
         break;

     default:
         P3SEL0 &= ~SMCLK_OUT;                 // SMCLK_OUT GPIO operation
         P3SEL1 &= ~SMCLK_OUT;                 // SMCLK_OUT GPIO operation
         P3OUT &= ~SMCLK_OUT;                  // Initial Value = Low / Off
         P3DIR &= ~SMCLK_OUT;                  // Direction = input
         break;
 }
 P3SEL0 &= ~DAC_CTRL_3;                 // DAC_CTRL_3 GPIO operation
 P3SEL1 &= ~DAC_CTRL_3;                 // DAC_CTRL_3 GPIO operation
 P3OUT &= ~DAC_CTRL_3;                  // Initial Value = Low / Off
 P3DIR &= ~DAC_CTRL_3;                  // Direction = input

 P3SEL0 &= ~IOT_LINK_CPU;               // IOT_LINK_CPU GPIO operation
 P3SEL1 &= ~IOT_LINK_CPU;               // IOT_LINK_CPU GPIO operation
 P3OUT &= ~IOT_LINK_CPU;                // Initial Value = Low / Off
 P3DIR |= IOT_LINK_CPU;                // Direction = output

 P3SEL0 &= ~IOT_EN_CPU;               // IOT_EN_CPU GPIO operation
 P3SEL1 &= ~IOT_EN_CPU;               // IOT_EN_CPU GPIO operation
 P3OUT &= ~IOT_EN_CPU;                // Initial Value = Low / Off
 P3DIR |= IOT_EN_CPU;                // Direction = output


//------------------------------------------------------------------------------
}
void Init_Port4(void){ // This function will initialize all pins in port 4
//------------------------------------------------------------------------------
 P4OUT = 0x00;                          // P4 set Low
 P4DIR = 0x00;                          // Set P4 direction to output

 P4SEL0 &= ~RESET_LCD;                  // RESET_LCD GPIO operation
 P4SEL1 &= ~RESET_LCD;                  // RESET_LCD GPIO operation
 P4OUT &= ~RESET_LCD;                   // Initial Value = Low / Off
 P4DIR |= RESET_LCD;                    // Direction = output

 P4SEL0 &= ~SW1;                        // SW1 set as I/0
 P4SEL1 &= ~SW1;                        // SW1 set as I/0
 P4DIR &= ~SW1;                         // SW1 Direction = input
 P4PUD |= SW1;                          // Configure pull-up resistor SW1
 P4REN |= SW1;                          // Enable pull-up resistor SW1
 P4IES |= SW1;                          // SW1 Hi/Lo edge interrupt
 P4IFG &= ~SW1;                         // IFG SW1 cleared
 P4IE |= SW1;                           // SW1 interrupt Enabled

 P4SEL0 |= UCA1RXD;                     // USCIA1RXD UART operation
 P4SEL1 &= ~UCA1RXD;                    // USCIA1RXD UART operation

 P4SEL0 |= UCA1TXD;                     // USCIA1TXD UART operation
 P4SEL1 &= ~UCA1TXD;                    // USCIA1TXD UART operation

 P4SEL0 &= ~UCB1_CS_LCD;                // UCB1_CS_LCD GPIO operation
 P4SEL1 &= ~UCB1_CS_LCD;                // UCB1_CS_LCD GPIO operation
 P4OUT |= UCB1_CS_LCD;                  // Set SPI_CS_LCD Off [High]
 P4DIR |= UCB1_CS_LCD;                  // Set SPI_CS_LCD direction to output

 P4SEL0 |= UCB1CLK;
 // UCB1CLK SPI BUS operation
 P4SEL1 &= ~UCB1CLK;                    // UCB1CLK SPI BUS operation

 P4SEL0 |= UCB1SIMO;                    // UCB1SIMO SPI BUS operation
 P4SEL1 &= ~UCB1SIMO;                   // UCB1SIMO SPI BUS operation

 P4SEL0 |= UCB1SOMI;                    // UCB1SOMI SPI BUS operation
 P4SEL1 &= ~UCB1SOMI;                   // UCB1SOMI SPI BUS operation
 //------------------------------------------------------------------------------
}

void Init_Port5(void){ // This function will initialize all pins in port 5
//------------------------------------------------------------------------------
    P5OUT = 0x00;                          // P5 set Low
    P5DIR = 0x00;                          // Set P5 direction to output

    P5SEL0 &= ~V_BAT;                 // V_BAT GPIO operation
    P5SEL1 &= ~V_BAT;                 // V_BAT GPIO operation
    P5OUT &= ~V_BAT;                  // Initial Value = Low / Off
    P5DIR &= ~V_BAT;                  // Direction = input

    P5SEL0 &= ~V_5;                 // V_5 GPIO operation
    P5SEL1 &= ~V_5;                 // V_5 GPIO operation
    P5OUT &= ~V_5;                  // Initial Value = Low / Off
    P5DIR &= ~V_5;                  // Direction = input

    P5SEL0 &= ~V_DAC;                 // V_DAC GPIO operation
    P5SEL1 &= ~V_DAC;                 // V_DAC GPIO operation
    P5OUT &= ~V_DAC;                  // Initial Value = Low / Off
    P5DIR &= ~V_DAC;                  // Direction = input

    P5SEL0 &= ~V3_3;                 // V3_3 GPIO operation
    P5SEL1 &= ~V3_3;                 // V3_3 GPIO operation
    P5OUT &= ~V3_3;                  // Initial Value = Low / Off
    P5DIR &= ~V3_3;                  // Direction = input

    P5SEL0 &= ~IOT_BOOT_CPU;        // IOT_BOOT_CPU GPIO operation
    P5SEL1 &= ~IOT_BOOT_CPU;        // IOT_BOOT_CPU GPIO operation
    P5OUT |= IOT_BOOT_CPU;         // Initial Value = High / On
    P5DIR |= IOT_BOOT_CPU;          // Direction = output
//------------------------------------------------------------------------------
}

void Init_Port6(void){ // This function will initialize all pins in port 6
//------------------------------------------------------------------------------
    P6OUT = 0x00;                         // P6 set Low
    P6DIR = 0x00;                         // Set P6 direction to output

    P6SEL0 |= L_FORWARD;                 // L_FORWARD TB3.1 operation
    P6SEL1 &= ~L_FORWARD;                  // L_FORWARD TB3.1 operation
    P6DIR |= L_FORWARD;                   // Direction = output

    P6SEL0 |= R_FORWARD;                 // R_FORWARD TB3.2 operation
    P6SEL1 &= ~R_FORWARD;                  // R_FORWARD TB3.2 operation
    P6DIR |= R_FORWARD;                   // Direction = output

    P6SEL0 |= L_REVERSE;                 // L_REVERSE TB3.3 operation
    P6SEL1 &= ~L_REVERSE;                  // L_REVERSE TB3.3 operation
    P6DIR |= L_REVERSE;                   // Direction = output

    P6SEL0 |= R_REVERSE;                 // R_REVERSE TB3.4 operation
    P6SEL1 &= ~R_REVERSE;                  // R_REVERSE TB3.4 operation
    P6DIR |= R_REVERSE;                   // Direction = output

    P6SEL0 |= LCD_BACKLITE;               // LCD_BACKLITE TB3.5 operation
    P6SEL1 &= ~LCD_BACKLITE;              // LCD_BACKLITE TB3.5 operation
    P6DIR |= LCD_BACKLITE;                // Direction = output

    P6SEL0 &= ~P6_5;                 // P6_5 GPIO operation
    P6SEL1 &= ~P6_5;                 // P6_5 GPIO operation
    P6OUT &= ~P6_5;                  // Initial Value = Low / Off
    P6DIR &= ~P6_5;                  // Direction = input


    P6SEL0 &= ~GRN_LED;                 // GRN_LED GPIO operation
    P6SEL1 &= ~GRN_LED;                 // GRN_LED GPIO operation
    P6OUT &= ~GRN_LED;                  // Initial Value = Low / Off
    P6DIR |= GRN_LED;                   // Direction = output


//------------------------------------------------------------------------------
    }

void Init_Ports(void){ // This calls all the port initialization functions
    //------------------------------------------------------------------------------

    Init_Port1();
    Init_Port2();
    Init_Port3(USE_GPIO);
    Init_Port4();
    Init_Port5();
    Init_Port6();
    //------------------------------------------------------------------------------
}






