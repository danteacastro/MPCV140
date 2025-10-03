#pragma option -l;
#ifndef __AD71_H
#define __AD71_H
/*
        MPC Code Development System
        PIC16C71 Header File for A/D Operation  V1.20

                        AD71.H

        (c) Copyright 1995,96   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

        Use with any PIC16C7xx with a 4-channel A/D
*/

#define Global_Int_Enable    INTCON.GIE  = 1
#define Global_Int_Disable   INTCON.GIE  = 0
#define Enable_A2D_Int       INTCON.ADIE = 1
#define Clr_A2D_Int          ADCON0.ADIF = 0
#define Turn_A2D_On          ADCON0.ADON = 1
#define Turn_A2D_Off         ADCON0.ADON = 0
#define START_CONVERSION     ADCON0.GO   = 1
#define DONE_CONVERSION      !ADCON0.DONE_
#define A2D_Interrupt        ADCON0.ADIF

#define Ch0         0b00000000
#define Ch1         0b00001000
#define Ch2         0b00010000
#define Ch3         0b00011000

#define FOsc_2      0b00000000   // fosc/2
#define FOsc_8      0b01000000   // fosc/8
#define FOsc_32     0b10000000   // fosc/32
#define FRC         0b11000000   // RC osc.

#define ANA4_VDD    0b00000000   // RA0-RA3 analog,
#define ANA3_VREF   0b00000001   // RA0-RA2 analog, RA3 = VREF
#define ANA2_VDD    0b00000010   // RA0-RA1 analog, RA2-RA3 digital
#define ANA0        0b00000011   // RA0-RA3 digital


#define INIT_A2D(RAConf, Clk) { ADCON0 = Clk | 0x01; ADCON1 = RAConf; }

void Select_A2D_Ch(registerx channel);
unsigned char ConvertAD(void);

#endif

#pragma option +l;

