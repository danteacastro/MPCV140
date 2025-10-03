#pragma option v;

/*  Program:     14000AD.C  */

/*
   These routines may be adapted for any purpose when
   used with the MPC Code Development system.  No
   warranty is implied or given as to their usability
   for any purpose.

        (c) Copyright 1995,1996

        Byte Craft Limited
        Waterloo, Ontario
        Canada N2J 4E4
        (519) 888-6911

        Sherif Abdel-Kader

 This example shows how to read the A/D calibration table from the program
 memory of PIC14000 mixed signal controllers.

 Special thanks to Richard Hudson of Energizer for his help
 in debugging this code.
*/


#include <14000.h>

typedef unsigned short byte;

/* Base A/D calibration table address */
#define A2D_BASE      0xFC0

/* Offset of each of the calibration constants */
#define KREF_EXP      A2D_BASE + 0x000
#define KREF_MANT_HB  A2D_BASE + 0x001
#define KREF_MANT_MB  A2D_BASE + 0x002
#define KREF_MANT_LB  A2D_BASE + 0x003

#define VBG_EXP       A2D_BASE + 0x004
#define VBG_MANT_HB   A2D_BASE + 0x005
#define VBG_MANT_MB   A2D_BASE + 0x006
#define VBG_MANT_LB   A2D_BASE + 0x007

#define VTHRM_EXP     A2D_BASE + 0x008
#define VTHRM_MANT_HB A2D_BASE + 0x009
#define VTHRM_MANT_MB A2D_BASE + 0x00A
#define VTHRM_MANT_LB A2D_BASE + 0x00B

#define KTC_EXP       A2D_BASE + 0x00C
#define KTC_MANT_HB   A2D_BASE + 0x00D
#define KTC_MANT_MB   A2D_BASE + 0x00E
#define KTC_MANT_LB   A2D_BASE + 0x00F

#define KIN           A2D_BASE + 0x010

#define CHECKSUM_HB   A2D_BASE + 0x011
#define CHECKSUM_LB   A2D_BASE + 0x012


/*------- Function prototypes -------*/
/*
 * These prototypes can be used to return
 * the values of calibration constants in ROM.
 *
 */
byte Kref_Exp(void)     @ KREF_EXP;
byte Kref_Mant_Hb(void) @ KREF_MANT_HB;
byte Kref_Mant_MB(void) @ KREF_MANT_MB;
byte Kref_Mant_LB(void) @ KREF_MANT_LB;

byte Vbg_Exp(void)      @ VBG_EXP;
byte Vbg_Mant_Hb(void)  @ VBG_MANT_HB;
byte Vbg_Mant_Mb(void)  @ VBG_MANT_MB;
byte Vbg_Mant_Lb(void)  @ VBG_MANT_LB;

byte Vthrm_Exp(void)    @ VTHRM_EXP;
byte Vthrm_Mant_Hb(void)@ VTHRM_MANT_HB;
byte Vthrm_Mant_Mb(void)@ VTHRM_MANT_MB;
byte Vthrm_Mant_Lb(void)@ VTHRM_MANT_LB;

byte Ktc_Exp(void)      @ KTC_EXP;
byte Ktc_Mant_Hb(void)  @ KTC_MANT_HB;
byte Ktc_Mant_Mb(void)  @ KTC_MANT_MB;
byte Ktc_Mant_Lb(void)  @ KTC_MANT_LB;

byte Kin(void)          @ KIN;

byte Checksum_Hb(void)  @ CHECKSUM_HB;
byte Checksum_Lb(void)  @ CHECKSUM_LB;


/* Declare variables you wish to use to store calibration constants in */
byte Kref_exp;     // Variable in RAM to hold exponent of Kref
byte Kref_mant_hb; // High byte of Mantissa
byte Kref_mant_mb; // Middel byte of Mantissa
byte Kref_mant_lb; // Low byte of Mantissa

/*...and so on ...*/


void main(void)
{
 Kref_exp = Kref_Exp();
}


