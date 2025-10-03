/*
 * MPC Code Development System
 * Flash PIC Device Example Program
 *      16F8XX.C
 * This code may be adapted for any purpose
 * when used with the MPC Code Development
 * System.  No warranty is implied or given
 * as to their usability for any purpose.
 * 
 * (c) Copyright 2000 Byte Craft Limited
 * 421 King St.N., Waterloo, ON, Canada, N2J 4E4
 * VOICE: 1 (519) 888 6911
 * FAX  : 1 (519) 746 6751
 * email: support@bytecraft.com
 * 
 * REVISION HISTORY
 * V0.90b  AL     98/09  Initial Version.
 */

#pragma option v
#pragma option f0

#pragma memory ROM[0x100] @ 0x2100;
#asm
    dw 0x55,0xaa ; initialize the first two  byte of EEPROM
#endasm
const char eedata_string[] = "hello Byte Craft"; /* put this string in EEPROM */

#include <16f877.h>

char eeprom_address_low  @ EEADR;
char eeprom_address_high @ EEADRH;
char eeprom_data_low     @ EEDATA;
char eeprom_data_high    @ EEDATH;
unsigned long eeprom_temp_address;
unsigned long eeprom_temp_data;


char eeprom_r(eeprom_address_low)
{
        EECON1.RD_=1;
        return(EEDATA);
}

void eeprom_w(eeprom_address_low,eeprom_data_low)
{
        PIR2.EEIF=0; /* clear the 'write complete' flag */
        EECON1.WREN=1;
        EECON2=0x55;
        EECON2=0xAA;
        EECON1.WR_=1;
        while(!PIR2.EEIF); /* wait for write complete */        
        EECON1.WREN=0;
}


long flash_r(eeprom_temp_address)
{
        EEADR=eeprom_temp_address;
        EEADRH=eeprom_temp_address>>8;
        EECON1.EEPGD=1; /* point to program memory */
        EECON1.RD_=1; /* set read mode */
        NOP();
        NOP();

        *(&eeprom_temp_address+0)=EEDATA; /* re-use ptr as a temp */
        *(&eeprom_temp_address+1)=EEDATH;
        EECON1.EEPGD=0; /* point to program memory */
        return(eeprom_temp_address);
}


#define flash_w(ADDRESS,VALUE) eeprom_temp_address=ADDRESS;eeprom_temp_data=VALUE;do_flash_w()
void do_flash_w(void)
{
        eeprom_address_low=eeprom_temp_address;
        eeprom_address_high=eeprom_temp_address>>8;
        eeprom_data_low=eeprom_temp_data;
        eeprom_data_high=eeprom_temp_data>>8;
        EECON1.EEPGD=1;
        EECON1.WREN=1;
        EECON1.EEPGD=1; /* point to program memory */
        EECON2=0x55;
        EECON2=0xAA;
        EECON1.WR_=1;
        NOP();
        NOP();
        EECON1.WREN=0;
        EECON1.EEPGD=0; /* point to program memory */
}

void main(void)
{
       long l;
       int i;

       flash_w(0x200,0x0011); /* write l+1 to address 0x65 */
       l=flash_r(0x65); /* read address 0x56 */
       l++;
       flash_w(0x65,l+1); /* write l+1 to address 0x65 */

       i=eeprom_r(0x10);  /* read a byte from EEPROM */

       eeprom_w(0x10,i+1); /* write a byte to EEPROM */

       i=eeprom_r(0x10); /* read a byte from EEPROM */

       while(1);
}
