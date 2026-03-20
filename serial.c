//------------------------------------------------------------------------------
//
//  Description: Contains Serial initializations, Serial interrupts, and command processing
//
//  Jack Sterka
//  10/30/2025
//  Built with Code Composer Version: CCS12.8.0.00007_win64
//
//------------------------------------------------------------------------------

#include  "msp430.h"
#include  <string.h>
#include  "include/functions.h"
#include  "include/LCD.h"
#include  "include/ports.h"
#include  "include/macros.h"
#include <stdlib.h>

// IOT RECEIVE RING BUFFER
unsigned char IOT_Ring_Rx[SMALL_RING_SIZE];
volatile unsigned char iot_rx_wr = 0;
unsigned char iot_rx_rd = 0;
// IOT TRANSFER
unsigned char IOT_Tx[32];
volatile unsigned char iot_tx_index = 0;
// IOT PROCESS BUFFER
unsigned char IOT_Data[4][32];
volatile char iot_pb_index = 0;
// USB RECEIVE RING BUFFER
unsigned char USB_Ring_Rx[SMALL_RING_SIZE];
volatile unsigned char usb_rx_wr = 0;
unsigned char usb_rx_rd = 0;
// USB TRANSFER
unsigned char USB_Tx[32];
volatile unsigned char usb_tx_index = 0;
// USB PROCESS BUFFER
unsigned char usb_process_buffer[32];
volatile char usb_pb_index = 0;

// Commands
unsigned char AT[5]  = "AT\r\n";
// Flags
unsigned char iot_process = FALSE;
unsigned char usb_process = FALSE;
unsigned char tx_ready = FALSE;   // ENABLE UCA0 Transmit to IOT
unsigned char tx_pc_ready;        // Enable UCA1 Transmit to PC
unsigned char ip_address_found = FALSE;
unsigned char ssid_found = FALSE;
extern volatile unsigned char command_flag = FALSE;
extern unsigned char movement_ready;
unsigned char command_queued = FALSE;

unsigned char data_line;
unsigned char nextline;
unsigned char character = 0;
unsigned int count_OK = 0;
extern unsigned char movement;
extern unsigned char move_time;

extern char display_line[4][11];
extern volatile unsigned char display_changed;
extern unsigned char p8_state;
unsigned char done = FALSE;
unsigned char clear[32] = {"                                "};
unsigned char ip_address[16];
unsigned char ip_line;
unsigned char ssid[16];

unsigned char backlite_state = 0;  // Backlite flag

extern volatile unsigned char ping;  // ping flag

unsigned char one_time = 1;
// Wheel Process
extern unsigned char movement_ready;

// Command_process
extern unsigned char blackline_state;
extern volatile unsigned char timerb1r1_state;
extern volatile unsigned char stop_flag;


// Queue & Dequeue Globals
char command_queue[MAX_QUEUE];      // array that stores commands
unsigned int time_queue[MAX_QUEUE]; // array that stores movement times for each command
int head = 0;
int tail = 0;
int count = 0;

//------------------------------------------------------------------------------
// Name: Init_Serial_UCA0
//
// Description: Initializes eUSCI_A0 for UART communication with the IOT
//              Configures baud rate, frame format, and enables RX
//              interrupts.
//
//                                           TX error (%) RX error (%)
//      BRCLK Baudrate UCOS16 UCBRx UCFx UCSx   neg pos    neg pos
//     8000000   4800    1    104    2  0xD6 -0.08 0.04 -0.10 0.14
//     8000000   9600    1     52    1  0x49 -0.08 0.04 -0.10 0.14
//     8000000  19200    1     26    0  0xB6 -0.08 0.16 -0.28 0.20
//     8000000  57600    1      8   10  0xF7 -0.32 0.32 -1.00 0.36
//     8000000 115200    1      4    5  0x55 -0.80 0.64 -1.12 1.76
//     8000000 460800    0     17    0  0x4A -2.72 2.56 -3.76 7.28
//------------------------------------------------------------------------------
void Init_Serial_UCA0(char speed){

// Configure eUSCI_A0 for UART mode
 UCA0CTLW0 = 0;
 UCA0CTLW0 |= UCSWRST ; // Put eUSCI in reset
 UCA0CTLW0 |= UCSSEL__SMCLK; // Set SMCLK as fBRCLK
 UCA0CTLW0 &= ~UCMSB; // MSB, LSB select
 UCA0CTLW0 &= ~UCSPB; // UCSPB = 0(1 stop bit) OR 1(2 stop bits)
 UCA0CTLW0 &= ~UCPEN; // No Parity
 UCA0CTLW0 &= ~UCSYNC;
 UCA0CTLW0 &= ~UC7BIT;
 UCA0CTLW0 |= UCMODE_0;
// BRCLK Baudrate UCOS16 UCBRx UCFx UCSx   neg pos    neg pos
// 8000000 115200    1      4    5  0x55 -0.80 0.64 -1.12 1.76
// UCA?MCTLW = UCSx + UCFx + UCOS16
 UCA0BRW = 4 ; // 115,200 baud
 UCA0MCTLW = 0x5551 ;
 UCA0CTLW0 &= ~UCSWRST ; // release from reset
 UCA0TXBUF = 0x00; // Prime the Pump
 UCA0IE |= UCRXIE; // Enable RX interrupt
//------------------------------------------------------------------------------
}



//------------------------------------------------------------------------------
// Name: Init_Serial_UCA1
//
// Description: Initializes eUSCI_A1 for UART communication with the USB/PC
//              Configures baud rate, frame format, and enables RX
//              interrupts.
//
//                                           TX error (%) RX error (%)
//      BRCLK Baudrate UCOS16 UCBRx UCFx UCSx   neg pos    neg pos
//     8000000   4800    1    104    2  0xD6 -0.08 0.04 -0.10 0.14
//     8000000   9600    1     52    1  0x49 -0.08 0.04 -0.10 0.14
//     8000000  19200    1     26    0  0xB6 -0.08 0.16 -0.28 0.20
//     8000000  57600    1      8   10  0xF7 -0.32 0.32 -1.00 0.36
//     8000000 115200    1      4    5  0x55 -0.80 0.64 -1.12 1.76
//     8000000 460800    0     17    0  0x4A -2.72 2.56 -3.76 7.28
//------------------------------------------------------------------------------
void Init_Serial_UCA1(char speed){

// Configure eUSCI_A1 for UART mode
 tx_pc_ready = FALSE;
 UCA1CTLW0 = 0;
 UCA1CTLW0 |= UCSWRST ; // Put eUSCI in reset
 UCA1CTLW0 |= UCSSEL__SMCLK; // Set SMCLK as fBRCLK
 UCA1CTLW0 &= ~UCMSB; // MSB, LSB select
 UCA1CTLW0 &= ~UCSPB; // UCSPB = 0(1 stop bit) OR 1(2 stop bits)
 UCA1CTLW0 &= ~UCPEN; // No Parity
 UCA1CTLW0 &= ~UCSYNC;
 UCA1CTLW0 &= ~UC7BIT;
 UCA1CTLW0 |= UCMODE_0;
// BRCLK Baudrate UCOS16 UCBRx UCFx UCSx neg pos neg pos
// 8000000 115200 1 4 5 0x55 -0.80 0.64 -1.12 1.76
// UCA?MCTLW = UCSx + UCFx + UCOS16
 UCA1BRW = 4 ; // 115,200 baud
 UCA1MCTLW = 0x5551 ;
 UCA1CTLW0 &= ~UCSWRST ; // release from reset
 UCA1TXBUF = 0x00; // Prime the Pump
 UCA1IE |= UCRXIE; // Enable RX interrupt
//------------------------------------------------------------------------------
}

//------------------------------------------------------------------------------
// Interrupt name: eUSCI_A0_ISR
// Description: This interrupt transmits and receives to serial communication port UCA0
//------------------------------------------------------------------------------
#pragma vector = EUSCI_A0_VECTOR
__interrupt void eUSCI_A0_ISR(void){

 char iot_receive;
 switch(__even_in_range(UCA0IV,0x08)){
 case 0: break; //Vector 0 - no interrupt

 case 2: // Vector 2 – Rx0IFG
     iot_receive = UCA0RXBUF;
     IOT_Ring_Rx[iot_rx_wr] = iot_receive; // Add to Ring Buffer & increment write
     iot_rx_wr = (iot_rx_wr + 1) % SMALL_RING_SIZE;
     /*
     if(iot_rx_wr >= sizeof(IOT_Ring_Rx))
     {
         iot_rx_wr = BEGINNING;              // circular buffer back to beginning
     }
     */

     UCA1TXBUF = iot_receive; // transmit to other port (USCI_A1_TX)
     // UCA0TXBUF = iot_receive; // Transmit out the same port (USCI_A0)
     // UCA1IE |= UCTXIE;      // Enable Tx interrupt
 break;
 case 4: // Vector 4 – Tx0IFG
     UCA0TXBUF = IOT_Tx[iot_tx_index]; // Transmit Current Indexed value
     IOT_Tx[iot_tx_index++] = NULL;
      if(IOT_Tx[iot_tx_index] == NULL) // Is the next pb_index location NULL - End of Command
      {
          UCA0IE &= ~UCTXIE; // Disable TX interrupt
          iot_pb_index = 0;
          iot_tx_index = 0;

      }
      break;

 default: break;
 }
}//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Interrupt name: eUSCI_A1_ISR
// Description: This interrupt transmits and receives through UCA1
//------------------------------------------------------------------------------
#pragma vector = EUSCI_A1_VECTOR
__interrupt void eUSCI_A1_ISR(void){

 char usb_value;
 switch(__even_in_range(UCA1IV,0x08)){
     case 0: break; //Vector 0 - no interrupt

     case 2: // Vector 2 - Rx1IFG
         usb_value = UCA1RXBUF;
         USB_Ring_Rx[usb_rx_wr++] = usb_value;   // Add to Ring Buffer
         if(usb_rx_wr >= sizeof(USB_Ring_Rx)){   // If index read index greater than Ring size
             usb_rx_wr = BEGINNING;              // Set ring buffer back to beginning
         }
         tx_pc_ready = TRUE;         // Flag to begin storage in process buffer
         UCA0TXBUF = usb_value;      // transmit to other port (USCI_A0_TX)
     break;
     case 4: // Vector 4 - TXIFG
         if(tx_pc_ready)
         {
             UCA1TXBUF = USB_Tx[usb_tx_index]; // Transmit Current Indexed value
             USB_Tx[usb_tx_index++] = NULL;    // Set current transmit index to null, then increment index
             if(USB_Tx[usb_tx_index] == NULL) // Is the next pb_index location NULL - End of Command
             {
                  UCA0IE &= ~UCTXIE; // Disable TX interrupt
                  usb_pb_index = 0;  // Reset process buffer index
                  usb_tx_index = 0;  // Reset transmit index
             }
         }
         break;
     default:
         break;
 }
 //------------------------------------------------------------------------------
}

//------------------------------------------------------------------------------
// Function name: Init_Serial
// Description: Initialize Both Serial Ports
//------------------------------------------------------------------------------
void Init_Serial(void)
{
    Init_Serial_UCA0(0); // Initialize Serial Port UCA0
    Init_Serial_UCA1(0); // Initialize Serial Port UCA1
}

//------------------------------------------------------------------------------
// Function name: USCI_A0_transmit
// Description: Transmit Function for USCI_A0 (IOT)
//------------------------------------------------------------------------------
void USCI_A0_transmit(void){

 iot_tx_index = 0; // Set trasmit array index to first location
 UCA0IE |= UCTXIE; // Enable TX interrupt
}

//------------------------------------------------------------------------------
// Function name: IOT_Process
// Description: Place Received Data into process buffer
//              Activate IOT Parse to search for important data
//              If a command is identified, activate the Parse command function
//              If other important data is found like an IP,SSID,etc
//              send it to be transmitted
//------------------------------------------------------------------------------
void IOT_Process(void) // Process IOT messages
{
    unsigned int i;
    unsigned int iot_rx_wr_temp;
    iot_rx_wr_temp = iot_rx_wr;
    if(ping)
    {
        ping = FALSE;
        P6OUT &= ~GRN_LED;
        strcpy(IOT_Tx,"AT+PING=\"www.google.com\"\r\n\0");
        USCI_A0_transmit();
    }
        if(iot_rx_wr_temp != iot_rx_rd) // Determine if IOT is available
        {
        IOT_Data[data_line][character] = IOT_Ring_Rx[iot_rx_rd];
        iot_rx_rd = (iot_rx_rd + 1) % SMALL_RING_SIZE;
        IOT_Parse(data_line, character);
        if(IOT_Data[data_line][character] == 0x0A)
        {
            if(ip_address_found == TRUE)
            {
                extract_ip_ssid(data_line, ip_address);
                strncpy(display_line[2], ip_address, LINE_LENGTH);
                display_line[2][LINE_LENGTH] = '\0'; // terminate manually
                strncpy(display_line[3], ip_address + LINE_LENGTH, LINE_LENGTH);
                display_line[3][LINE_LENGTH] = '\0'; // terminate manually
                display_changed = TRUE;
                ip_address_found = FALSE;
                strcpy(IOT_Tx,"AT+CWJAP?\r\n\0");
                USCI_A0_transmit();
            }
            if(ssid_found == TRUE)
            {
                extract_ip_ssid(data_line, ssid);
                strncpy(display_line[0], ssid, LINE_LENGTH);
                display_changed = TRUE;
                ssid_found = FALSE;
            }
            if(command_flag == TRUE)
            {
                Parse_Command(data_line);
                command_flag = FALSE;
            }
            for(i = 0; i < 32; i++) // Clear next line of Process Buffer
            {
                IOT_Data[nextline][i] = '\0';
            }
            character = 0;
            data_line++;
            if(data_line >= 4)
            {
                data_line = 0;
            }
            nextline = data_line + 1;
            if(nextline >= 4)
            {
                nextline = 0;
            }

        }
        else
        {
            character++;
            if(character > 31)
            {
                character = 31;
            }
        }
    }

}
//------------------------------------------------------------------------------
// Function name: IOT_Parse
// Parameters:  char buffer - current line of process buffer (IOT_DATA)
//              char index  - current index of process buffer (IOT_DATA)
// Description: Search for Important IOT Data such as Commands,IP,SSID,etc
//------------------------------------------------------------------------------
void IOT_Parse(char buffer, char index)
{
    // Received Message Outline: "+IPD,0,13:Hello World/r/n"
    // +IPD: Indication of Additional Incoming Packet Data
    // 0: represents the source of the message. This varies
    // 13: number of characters in message (includes /r/n)
    int i;
    switch(index)
           {
            case 0:
              if(IOT_Data[buffer][index] == '+') // Got "+"
              {
                /*test_Value++;
                if(test_Value)
                {
                    RED_LED_ON;
                }
                */
                // IOT_parse = 1;
              }
            case 1:
                if(IOT_Data[buffer][index] == 'K'){ // Got O"K"
                    count_OK++;
                    switch(count_OK)
                    {
                    case 1:
                        strcpy(IOT_Tx,"AT+CIPMUX=1\r\n\0");
                        USCI_A0_transmit();
                        break;
                    case 2:
                        strcpy(IOT_Tx,"AT+CIPSERVER=1,4267\r\n\0");
                        USCI_A0_transmit();
                        break;
                    default:
                    break;
                    }
                }
              break;
            case 3:
                if(IOT_Data[buffer][index] == 'J') // +CW"J"AP:
                {
                    ssid_found = TRUE;
                     for(i=0; i<sizeof(ssid); i++)
                     {
                         ssid[i] = 0;
                     }
                }
                break;
            case 4:
              if(IOT_Data[buffer][index] == 'y') // Got read"y"
              {
                /* for(i=0; i<sizeof(AT); i++)
                {
                    IOT_Tx[i] = AT[i];
                }
                */
              strcpy(IOT_Tx,"AT+SYSSTORE=0\r\n\0");
              USCI_A0_transmit();
              // boot_state = 1;
              // RED_LED_ON;
              // GRN_LED_OFF;
              }
              break;
            case 5:
              if(IOT_Data[buffer][index] == 'G') // WIFI GOT IP
              {
                  /*
                  for(i=0; i<sizeof(ip_mac); i++)
                  {
                      IOT_Tx[i] = ip_mac[i];
                  }
                  */
                  strcpy(IOT_Tx,"AT+CIFSR\r\n\0");
                  USCI_A0_transmit();

              }
            break;
            case 7:
              /*
              if(IOT_Data[buffer][index] == 'N') // WIFI CO"N"NECTED
              {
                  strcpy(IOT_Tx,"AT+CWJAP?\r\n\0");
                  USCI_A0_transmit();
              }
              */
            break;
            case 10:
              if(IOT_Data[buffer][index] == 'I')
              {
                ip_address_found = TRUE;
                strcpy(display_line[1], "IP Address");
                for(i=0; i<sizeof(ip_address); i++)
                {
                    ip_address[i] = 0;
                }
                display_changed = 1;
                // iot_index = 0;
              }
              if(IOT_Data[buffer][index] == '^') // Got "^"
              {
                  command_flag = TRUE;
              }
              break;
            case 11:

            break;
            default:
            break;
           }

}
//------------------------------------------------------------------------------
// Function name: extract_ip_ssid
// Parameters:  unsigned char line - line of process buffer (IOT_DATA) where IP or SSID is found
//              char *out  - Outputs location of IP or SSID
// Description: Transfer IP or SSID in process buffer into an array in memory
//------------------------------------------------------------------------------
void extract_ip_ssid(unsigned char line, char *out)
{
    int i = 0;
    int j = 0;
    while(IOT_Data[line][i] != '"' && (IOT_Data[line][i] != '\0')){
        i++;
    }
    i++;
    while(IOT_Data[line][i] != '"' && (IOT_Data[line][i] != '\0')){
            out[j++] = IOT_Data[line][i++];
    }
    out[j] = '\0';
}

//------------------------------------------------------------------------------
// Function name: Parse_Command
// Parameters:  unsigned char line - line of process buffer (IOT_DATA) where command is
// Description: Determine what the command received is and perform the appropriate command
//------------------------------------------------------------------------------
void Parse_Command(unsigned char line)
{
    P1OUT |= RED_LED;                     // RED LED ON
    P1OUT &= ~RED_LED;                     // RED LED OFF

    // Local Variables
    unsigned char pin[5];          // Array to compare security pin
    unsigned int timeunits = 0;    // Stores the amount of time to perform command
    unsigned char command;         // Stores the command symbol
    unsigned char time_str[5];     // Array used to convert character time into integer time
    unsigned int i;                // Used to increment for loops

    for(i = 0; i < 4; i++)
    {
    pin[i] = IOT_Data[line][11+i];     // Get pin
    }
    pin[4] = '\0';

    if(strcmp(pin, "1204") != 0){     // Check if Security Pin matches
        P1OUT ^= RED_LED;
        return;  // Wrong pin
    }
    command = IOT_Data[line][15];           // Get Command
    for(i = 0; i < 4; i++)
    {
        time_str[i] = IOT_Data[line][16+i];  // Get Timeunits
    }
    time_str[4] = '\0';
    for(i = 0; i < 4; i++)              // Convert character timeunits into integer
        {
           switch(i)
           {
           case 0:
               timeunits = timeunits + 1000 * (time_str[i] - '0') ;
               break;
           case 1:
               timeunits = timeunits + 100 * (time_str[i] - '0');
               break;
           case 2:
               timeunits = timeunits + 10 * (time_str[i] - '0');
               break;
           case 3:
               timeunits = timeunits + (time_str[i] - '0');
               break;
           }
        }
    if(command == '8')       // Arrived at 8 Command
    {
        Queue_Command('F', 30);
        Queue_Command('R', 9);
        Queue_Command('F', 22);
        Queue_Command('R', 10);
    }
    else if(command == 'I')  // Intercept Command
    {
        P2OUT |= IR_LED; // IR LED ON
        timerb1r1_state = TEN_SEC;
        Start_Pause_Timer();
        blackline_state = PAUSE1;
    }
    else if(command == 'S')  // STOP Command
    {
        stop_flag = TRUE;

    }
    else if(command == 'D')  // Backlite Command
            {
                backlite_state = !backlite_state;
                if(backlite_state)
                {
                    LCD_BACKLITE_DIMING = PERCENT_50; // P6.5 LCD_BACKLITE On Dimming percent


                }
                else
                {
                    LCD_BACKLITE_DIMING = 0; // P6.5 LCD_BACKLITE On Dimming percent
                }

            }
    else if(command == 'A')         // Command for "Arrived at 0X"
    {
        strcpy(display_line[1], "          ");
        strcpy(display_line[2], "          ");

        if(timeunits == 0)
        {
            strcpy(display_line[0], "Arrived 00");
            display_changed = TRUE;
        }
        else if(timeunits == 1)
        {
            strcpy(display_line[0], "Arrived 01");
            display_changed = TRUE;
        }
        else if(timeunits == 2)
        {
            strcpy(display_line[0], "Arrived 02");
            display_changed = TRUE;
        }
        else if(timeunits == 3)
        {
            strcpy(display_line[0], "Arrived 03");
            display_changed = TRUE;
        }
        else if(timeunits == 4)
        {
            strcpy(display_line[0], "Arrived 04");
            display_changed = TRUE;
        }
        else if(timeunits == 5)
        {
            strcpy(display_line[0], "Arrived 05");
            display_changed = TRUE;
        }
        else if(timeunits == 6)
        {
            strcpy(display_line[0], "Arrived 06");
            display_changed = TRUE;
        }
        else if(timeunits == 7)
        {
            strcpy(display_line[0], "Arrived 07");
            display_changed = TRUE;
        }
        else if(timeunits == 8)
        {
            strcpy(display_line[0], "Arrived 08");
            display_changed = TRUE;
        }

    }
    else   // Movement Commands
    {
        Queue_Command(command, timeunits);
    }
    for(i = 0; i < 5; i++)         // Display the last Command
    {
        display_line[3][i] = IOT_Data[line][15+i];
    }
    display_changed = TRUE;

}

//------------------------------------------------------------------------------
// Function name: Queue_Command
// Parameters:  char command - Stores command character
//              int duration - Stores time to perform the command
// Description: Adds command into queue
//              Used when multiple commands are received while currently performing command
//------------------------------------------------------------------------------

void Queue_Command(char command, int duration)
{
    if (count < MAX_QUEUE)
    {
            command_queue[tail] = command;
            time_queue[tail] = duration;
            tail = (tail + 1) % MAX_QUEUE;
            count++;
    }
}
//------------------------------------------------------------------------------
// Function name: Dequeue_Command
// Parameters:  char *command          - Points to running command in queue
//              unsigned int *duration - Points to running command time in queue
// Description: Removes command being ran from queue
//------------------------------------------------------------------------------

void Dequeue_Command(char *command, unsigned int *duration) {
    if (count > 0) {
        *command = command_queue[head];
        *duration = time_queue[head];
        head = (head + 1) % MAX_QUEUE;
        count--;
        movement_ready = TRUE;
    }
}


