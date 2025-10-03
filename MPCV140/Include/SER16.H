#ifndef __SER16_H
#define __SER16_H
/*
        MPC Code Development System
        PIC17x Header File for Serial Communications  V1.21

                        SER16.H

        (c) Copyright 1995,96   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

V1.21	AL  28/08/97  Added definition for __SWAPF

*/

#define TRUE  1
#define FALSE 0

#define Set_Async_Mode  TXSTA.SYNC = 0
#define Set_8bit_Tx     TXSTA.TX9  = 0
#define Set_9bit_Tx     TXSTA.TX9  = 1
#define Enable_Tx       TXSTA.TXEN = 1
#define Set_Serial_Pins RCSTA.SPEN = 1
#define Set_RA4_RA5     RCSTA.SPEN = 0
#define Set_8bit_Rx     RCSTA.RX9  = 0
#define Set_9bit_Rx     RCSTA.RX9  = 1
#define Enable_Rx       RCSTA.CREN = 1
#define Parity_Bit_Tx   TXSTA.TX9D
#define Parity_Bit_Rx   RCSTA.RX9D
#define Char_Rxd        PIR.RBFL
#define Char_Txd        PIR.TBMT
#define Enable_Tx_Int   PIE.TXIE = 1
#define Enable_Rx_Int   PIE.RCIE = 1
#define Disable_Tx_Int  PIE.TXIE = 0
#define Disable_Rx_Int  PIE.RCIE = 0

bits Ser_Status = 0;
#define Received   Ser_Status.0
#define Sent       Ser_Status.1

#if defined(ODD_PARITY) || defined(EVEN_PARITY)
  #define Parity_Err Ser_Status.2
  bits parity;
  #define Parity parity.0
  char __data;
#endif
  
void Setup_Async_Mode(registerw SPBRG_value);
void Transmit(registerw SerOutData);
char Receive(void);
void Generate_Parity(char __data);

#ifndef __SWAPF
#define __SWAPF(file,d) #asm( swapf file,d)
#endif

#endif

