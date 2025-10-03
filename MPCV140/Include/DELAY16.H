
#pragma option -l;
#ifndef __DELAY16_H
#define __DELAY16_H
/*
        MPC Code Development System
        PIC17CXX Header File for Delay Library  V1.11

                        DELAY16.H

        (c) Copyright 1995,96   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

   These routines may be adapted for any purpose when
   used with the MPC Code Development system.  No
   warranty is implied or given as to their usability
   for any purpose.

*/

void Delay_Ms_25MHz(registerw delay);
void Delay_Ms_20MHz(registerw delay);
void Delay_Ms_16MHz(registerw delay);
void Delay_Ms_8MHz (registerw delay);
void Delay_Ms_4MHz (registerw delay);
void Delay_Ms_2MHz (registerw delay);
void Delay_Ms_1MHz (registerw delay);

void Delay_Us_25MHz(registerw delay);
void Delay_Us_20MHz(registerw delay);
void Delay_Us_16MHz(registerw delay);

void Delay_10xUs_8MHz(registerw delay);
void Delay_10xUs_4MHz(registerw delay);
void Delay_10xUs_2MHz(registerw delay);

#endif

#pragma option +l;

