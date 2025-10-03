#pragma option v;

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
*/
/* This file may not be distributed in whole or in part in any form        */
/* without a specific written licence                                      */
/* from Byte Craft Limited                                                 */


#pragma option v;
#include <17C44.h>   // Replace with whatever PICxxxx device you use

#include <math.h>

unsigned long __HiWord;      // Must declare this to get high word

unsigned long l1,l2, l3, l4;

#if defined(__MUL)   // for PICs that have MUL must use alternate routine

  unsigned long __MUL16x16();
#endif

void main()
{
 l1 = 0x1234;
 l2 = 0x8765;

#if defined(__MUL)
 __longAC = l1;
 __longIX = l2;
 l3 = __MUL16x16();
#else
 l3 = l1*l2;
#endif

 
 l4 = __HiWord;
/*
   Now l3 = 0x9A84   and l4 = 0x09A0
 */
}


/***************************************************************************/
/*                                                                         */
/*                                                                         */
/*   This 16x16 multiply returns a 32 bit result and may                   */
/*   be used to replace the 16 X 16 multiply in the MPC12                  */
/*   library.                                                              */
/*                                                                         */
/*   Walter Banks                                                          */
/*                                                                         */
/*             Xh Xl                                                       */
/*             Yh Yl                                                       */
/*             =====                                                       */
/*             (XlYl)                                                      */
/*           (XhYl)                                                        */
/*           (YhYl)                                                        */
/*         (XhYh)                                                          */
/*           8 8 8 8                                                       */
/*         ===========                                                     */
/*          R3R2R1R0                                                       */
/*                                                                         */
/***************************************************************************/

#if defined(__MUL)
unsigned long __MUL16x16(void)
{
  unsigned char R0 @ &_t;
  unsigned char R1 @ &_u;
  unsigned char R2 @ &__HiWord;
  unsigned char R3 @ &__HiWord+1;
                                             
  R0 =  *(&__longAC) * *(&__longIX);           // Xl * Yl
  R1 =  PRODH;
  R1 += (*(&__longAC+1) * (*(&__longIX  )));   // Xh * Yl
  R2 =  (ALUSTA & 0x01) + PRODH;
  R1 += (*(&__longAC  ) * (*(&__longIX+1)));   // Xl * Yh
  R2 += (ALUSTA & 0x01) + PRODH;
  R2 += (*(&__longAC+1) * (*(&__longIX+1)));   // Xh * Yh
  R3 =  (ALUSTA & 0x01) + PRODH;

  return *(unsigned long *)&R0;
}
#endif

