#pragma option -l;
#ifndef __EE14_H
#define __EE14_H
/*
        MPC Code Development System
        PIC16C8x Header File for Data EEPROM Access  V2.0

                        EE14.H

        (c) Copyright 1995   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader
*/


#define Enable_EE_WR_Int   INTCON.EEIE = 1
#define Enable_EE_WR       EECON1.WREN = 1
#define Disable_EE_WR      EECON1.WREN = 0
#define EEProm_Rd          EECON1.RD   = 1
#define Global_Int_Disable INTCON.GIE  = 0
#define Global_Int_Enable  INTCON.GIE  = 1
#define Clr_EE_Int         INTCON.EEIF = 0
#define EEProm_WR_Err      EECON1.WRERR
#define Do_EE_Write        #asm( BSF 0x08,1)
#define EEProm_Writing     EECON1.WR
#define EEProm_WR_Int      EECON1.EEIF

int Read_EEProm(registerw addr);
void Write_EEProm(registerx addr, registerw data);

#endif

#pragma option +l;
