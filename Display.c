//------------------------------------------------------------------------------
//
//  Description: Contains Display Functions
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


// globals

extern unsigned int ADC_Thumb_Detect;
extern unsigned int ADC_Left_Detect;
extern unsigned int ADC_Right_Detect;
extern char display_line[4][11];
extern volatile unsigned char display_changed;
char time_char[5];
extern volatile unsigned char update_display;


//------------------------------------------------------------------------------
// Name: Display_Process
//
// Description: Changes LCD display once it has been changed after 200 MS
//
//------------------------------------------------------------------------------
void Display_Process(void){
  if(update_display){
    update_display = 0;
    if(display_changed){
      display_changed = 0;
      Display_Update(0,0,0,0);
    }
  }
}


//------------------------------------------------------------------------------
// Name: Emitter_Display
//
// Description: Displays ADC values for Left detector, Right detector, and thumbwheel
//
//------------------------------------------------------------------------------
void Emitter_Display(void)
    {
    if(P2OUT & IR_LED)
    {
        strcpy(display_line[0], "Emitter On");
    }
    else
    {
        strcpy(display_line[0], "EmitterOff");
    }
            strcpy(display_line[1], "Left: ");
            strcpy(display_line[2], "Right:");
            strcpy(display_line[3], "Thumb:");
            HEXtoBCD(ADC_Left_Detect);
            adc_line(2,6);
            HEXtoBCD(ADC_Right_Detect);
            adc_line(3,6);
            HEXtoBCD(ADC_Thumb_Detect);
            adc_line(4,6);
            display_changed = TRUE;

    }


//-----------------------------------------------------------------
// Hex to BCD Conversion
// Convert a Hex number to a BCD for display on an LCD or monitor
//
//-----------------------------------------------------------------
void MStoBCD(int time_value)
{
    int i;
    int value = 0;
    for(i=0; i < 4; i++)
    {
        time_char[i] = '0';
    }
    while (time_value > 999)
    {
        time_value = time_value - 1000;
        value = value + 1;
        time_char[0] = 0x30 + value;
    }
    value = 0;
    while (time_value > 99)
    {
        time_value = time_value - 100;
        value = value + 1;
        time_char[1] = 0x30 + value;
    }
    value = 0;
    while (time_value > 9)
    {
        time_value = time_value - 10;
        value = value + 1;
        time_char[2] = 0x30 + value;
    }
    time_char[3] = '.';
    time_char[4] = 0x30 + time_value;
}

//-------------------------------------------------------------
// Display the time (XXX.X ms) at given line and position
//-------------------------------------------------------------
void time_line_ms(char line, char location)
{
    unsigned int real_line = line - 1;
    int i;

    for(i = 0; i < 5; i++) {
        display_line[real_line][location + i] = time_char[i];
    }

}




