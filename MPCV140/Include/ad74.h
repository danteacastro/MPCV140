#pragma option -l;
#ifndef __AD74_H
#define __AD74_H
/*
        MPC Code Development System
        PIC16C7x Header File for A/D Operation  V1.20

                        AD74.H

        (c) Copyright 1995,96   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

        Use with PIC16C7xx with an 8-channel A/D
*/

#define Global_Int_Enable    INTCON.GIE  = 1
#define Global_Int_Disable   INTCON.GIE  = 0
#define Enable_A2D_Int       INTCON.ADIE = 1
#define Clr_A2D_Int          ADCON0.ADIF = 0
#define Turn_A2D_On          ADCON0.ADON = 1
#define Turn_A2D_Off         ADCON0.ADON = 0
#define START_CONVERSION     ADCON0.GO   = 1
#define DONE_CONVERSION      !ADCON0.DONE_
#define A2D_Interrupt        PIR1.ADIF

#define Ch0         0b00000000
#define Ch1         0b00001000
#define Ch2         0b00010000
#define Ch3         0b00011000
#define Ch4         0b00100000
#define Ch5         0b00101000
#define Ch6         0b00110000
#define Ch7         0b00111000

#define FOsc_2      0b00000000 // fosc/2
#define FOsc_8      0b01000000 // fosc/8
#define FOsc_32     0b10000000 // fosc/32
#define FRC         0b11000000 // RC osc.

                               //---------------------------------------
                               // RA0 RA1 RA2 RA5 RA3 RE0 RE1 RE2  VREF
                               //---------------------------------------
#define ANA8_VDD   0b00000000  //  A   A   A   A   A   A   A   A    VDD
#define ANA7_VREF  0b00000001  //  A   A   A   A VREF  A   A   A    RA3
#define ANA5_VDDN  0b00000010  //  A   A   A   A   A   D   D   D    VDD
#define ANA4_VREFG 0b00000011  //  A   A   A   A VREF  D   D   D    RA3
#define ANA3_VDD   0b00000100  //  A   A   D   D   A   D   D   D    VDD
#define ANA2_VREF  0b00000101  //  A   A   D   D VREF  D   D   D    RA3
#define ANA0       0B00000111  //  D   D   D   D   D   D   D   D     -
                               //---------------------------------------

#define INIT_A2D(RAConf, Clk) { ADCON0 = Clk | 0x01; ADCON1 = RAConf; }

void Select_A2D_Ch(registerx channel);
unsigned char ConvertAD(void);

#endif

#pragma option +l;

