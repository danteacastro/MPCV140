#pragma library
#pragma option +l;

/************************************************************************
        MPC Code Development System
        Delay Library for 16-bit core PIC16CXX V1.12

                      DELAY16.LIB

        (c) Copyright 1995   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

   These routines may be adapted for any purpose when
   used with the MPC Code Development System.  No
   warranty is implied or given as to their usability
   for any purpose.

V1.12 April 4 1998 Fixed Delay_Ms_8MHz: changed 'goto DLMS4M2' to 'goto DLMS8M2'

        
************************************************************************/


/****************************************************

                    Delays in ms

****************************************************/

//----------------------------------------------------------------------
/*
   Clock Speed = 25MHz
   Inst. Clock =  6.25MHz
   Inst. dur.  = 160ns
*/
void Delay_Ms_25MHz(registerw delay)
{
#asm
   NOP                 ;1
   MOVWF __WImage      ;1

DLMS25M1
   RADIX DEC  ;Use decimal values
   MOVLW 249           ;1
   MOVWF FSR0          ;1

DLMS25M2               ;25 cycles
DLMS25M__  REPT  22
   NOP
ENDM
     DECFSZ FSR0       ;1
     goto  DLMS25M2    ;2

   DECFSZ __WImage     ;1
   goto DLMS25M1       ;2
#endasm
}
//----------------------------------------------------------------------
/*
   Clock Speed = 20MHz
   Inst. Clock =  5MHz
   Inst. dur.  = 0.2us
*/
void Delay_Ms_20MHz(registerw delay)
{
#asm
   NOP                 ;1
   MOVWF __WImage      ;1

DLMS20M1
   RADIX DEC  ;Use decimal values
   MOVLW 249           ;1
   MOVWF FSR0          ;1

DLMS20M2               ;20 cycles
DLMS20M__  REPT  17
   NOP
ENDM
     DECFSZ FSR0       ;1
     goto  DLMS20M2    ;2

   DECFSZ __WImage     ;1
   goto DLMS20M1       ;2
#endasm
}
//----------------------------------------------------------------------
/*
   Clock Speed = 16MHz
   Inst. Clock =  4MHz
   Inst. dur.  = 0.25us
*/
void Delay_Ms_16MHz(registerw delay)
{
#asm
   NOP    ;1
   MOVWF __WImage      ;1

DLMS16M1
   RADIX DEC  ;Use decimal values
   MOVLW 249           ;1
   MOVWF FSR0          ;1

DLMS16M2               ;16 cycles
DLMS16M__  REPT  13    ;13
     NOP
ENDM
     DECFSZ FSR0       ;1
     goto  DLMS16M2    ;2

   DECFSZ __WImage     ;1
   goto DLMS16M1       ;2
#endasm
}
//----------------------------------------------------------------------
/*
   Clock Speed = 8MHz
   Inst. Clock = 2MHz
   Inst. dur.  = 0.5us
*/
void Delay_Ms_8MHz(registerw delay)
{
#asm
   NOP    ;1
   MOVWF __WImage      ;1

DLMS8M1
   RADIX DEC  ;Use decimal values
   MOVLW 249           ;1
   MOVWF FSR0          ;1

DLMS8M2                ;8 cycles
DLMS8M__   REPT  5     ;5
   NOP
ENDM
     DECFSZ FSR0       ;1
     goto  DLMS8M2     ;2

   DECFSZ __WImage     ;1
   goto DLMS8M1        ;2
#endasm
}
//----------------------------------------------------------------------
/*
   Clock Speed = 4MHz
   Inst. Clock = 1MHz
   Inst. dur.  = 1us
*/
void Delay_Ms_4MHz(registerw delay)
{
#asm
   NOP    ;1
   MOVWF __WImage      ;1

DLMS4M1
   RADIX DEC  ;Use decimal values
   MOVLW 249           ;1
   MOVWF FSR0          ;1

DLMS4M2                ;4 cycles
     NOP               ;1
     DECFSZ FSR0       ;1
     goto  DLMS4M2     ;2

   DECFSZ __WImage     ;1
   goto DLMS4M1        ;2
#endasm
}
//----------------------------------------------------------------------
/*
   Clock Freq. = 2MHz
   Inst. Clock = 0.5Mhz
   Inst. duration = 2us
*/
void Delay_Ms_2MHz(registerw delay)
{
#asm
   NOP                 ;1
   MOVWF __WImage      ;1

DLMS2M1
   RADIX DEC  ;Use decimal values
   MOVLW 124           ;1
   MOVWF FSR0          ;1

DLMS2M2                ;4 cycles
     NOP               ;1
     DECFSZ FSR0       ;1
     goto  DLMS2M2     ;2

   DECFSZ __WImage     ;1
   goto DLMS2M1        ;2
#endasm
}
//----------------------------------------------------------------------
/*
   Clock Freq. = 1MHz
   Inst. Clock = 0.25Mhz
   Inst. duration = 4us
*/
void Delay_Ms_1MHz(registerw delay)
{
#asm
   NOP                 ;1
   MOVWF __WImage      ;1

DLMS1M1
   RADIX DEC  ;Use decimal values
   MOVLW 61            ;1
   MOVWF FSR0          ;1

DLMS1M2                ;
     NOP               ;1
     DECFSZ FSR0       ;1
     goto  DLMS1M2     ;2

   DECFSZ __WImage     ;1
   goto DLMS1M1        ;2
#endasm
}
//----------------------------------------------------------------------


/****************************************************

                    Delays in us

****************************************************/

//----------------------------------------------------------------------
/*
   Clock Freq. = 25MHz
   Inst. Clock =  6.25MHz
   Inst. dur.  = 160ns
*/
void Delay_Us_25MHz(registerw delay)   // -4% error
{
#asm
   NOP             ;1
   MOVWF __WImage  ;1
DLUS25M            ;6 cycles = 960ns
   NOP             ;1
   NOP             ;1
   NOP             ;1
   DECFSZ __WImage ;1
   goto   DLUS25M  ;2
#endasm
}
//----------------------------------------------------------------------
/*
   Clock Freq. = 20MHz
   Inst. Clock = 5MHz
   Inst. dur.  = 200ns
*/
void Delay_Us_20MHz(registerw delay)
{
#asm
   NOP             ;1
   MOVWF __WImage  ;1
DLUS20M
   NOP             ;1
   NOP             ;1
   DECFSZ __WImage ;1
   goto   DLUS20M  ;2
#endasm
}
//----------------------------------------------------------------------
/*
   Clock Freq. = 16MHz
   Inst. Clock = 4MHz
   Inst. dur.  = 250ns
*/
void Delay_Us_16MHz(registerw delay)
{
#asm
   NOP
   MOVWF __WImage
DLUS16M
   NOP
   DECFSZ __WImage
   goto   DLUS16M
#endasm
}
//----------------------------------------------------------------------


/****************************************************

                    Delays in 10*us

****************************************************/

//----------------------------------------------------------------------
/*
   Clock Freq. = 8MHz
   Inst. Clock = 2MHz
   Inst. dur.  = 500ns
*/
void Delay_10xUs_8MHz(registerw delay)
{
#asm
   NOP
   MOVWF __WImage
DL10XMS8M           ;20 cycles
DL10XMS8M__  REPT 17 ;17
   NOP
ENDM
   DECFSZ __WImage  ;1
   goto  DL10XMS8M  ;2
#endasm
}
//----------------------------------------------------------------------
/*
   Clock Freq. = 4MHz
   Inst. Clock = 1MHz
   Inst. dur.  = 1000ns
*/
void Delay_10xUs_4MHz(registerw delay)
{
#asm
   NOP
   MOVWF __WImage
DL10XMS4M           ;10 cycles
DL10XMS4M__  REPT 7  ;7
   NOP
ENDM
   DECFSZ __WImage  ;1
   goto  DL10XMS4M  ;2
#endasm
}
//----------------------------------------------------------------------
/*
   Clock Freq. = 2MHz
   Inst. Clock = 0.5MHz
   Inst. dur.  = 2000ns
*/
void Delay_10xUs_2MHz(registerw delay)
{
#asm
   NOP
   MOVWF __WImage
DL10XMS2M           ;5 cycles
   NOP
   NOP
   DECFSZ __WImage  ;1
   goto  DL10XMS2M  ;2
#endasm
}
//----------------------------------------------------------------------

#pragma endlibrary
  
