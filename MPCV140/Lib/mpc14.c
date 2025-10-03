#pragma library
#pragma option +l;
/***********************************************************************
   Multiply, Divide and Modulus routines for the MPC
   Code Development System.  These routines are used by
   the compiler as the MPC14.LIB library.

        Version 1.20

        (c) Copyright 1988,1991,1994-96

        Byte Craft Limited
        Waterloo, Ontario
        Canada N2J 4E4
        (519) 888-6911

        Walter Banks

   These routines may be adapted for any purpose when
   used with the MPC Code Development System.  No
   warranty is implied or given as to their usability
   for any purpose.


Revision history
----------------
V1.20  SAK   Changed return of results to standard C format
             General code cleanup
             Changed __MUL16x16 to generate 16-bit result, high word in __HiWord
             Changed __LDIV to clear STATUS.C if condition is false in if()
V1.21  AL    Fixed __MUL16x16, now handles a carry in __HiWord
************************************************************************/

//-----------------------------------------------------------------------
void __MUL16x16(void)
{
  unsigned char R0 @ &_t;
  unsigned char R1 @ &_u;
#if defined(__HiWord)
  unsigned char R2 @ &__HiWord;
  unsigned char R3 @ &__HiWord+1;
#endif

  R0 =  *(&__longAC) * *(&__longIX);           // Xl * Yl
  R1 =  FSR;
  R1 += (*(&__longAC+1) * (*(&__longIX  )));   // Xh * Yl
#if defined(__HiWord)
  R2 =  (STATUS & 0x01) + FSR;
#endif
  R1 += (*(&__longAC  ) * (*(&__longIX+1)));   // Xl * Yh
#if defined(__HiWord)
  R2 += ((STATUS & 0x01) + FSR);
  *(&__longAC)=(STATUS&0x01);
  R2 += (*(&__longAC+1) * (*(&__longIX+1)));   // Xh * Yh
  R3 =  (STATUS & 0x01) + FSR + *(&__longAC);
#endif
  FSR = R1;
  WREG= R0;
}
//-----------------------------------------------------------------------
unsigned char __MUL8x8(void)
{
  bits          R @ _r;
  bits          Q @ _q;
  unsigned char S @ _s;

  Q = WREG;
  WREG = FSR;
  FSR = S = R = 0;
  R.3 = 1;
  do
  {
    STATUS.C  = 0 ;    //  Clear carry bit in the status Reg.
    if (Q.0 == 1)
      FSR += WREG;     // High Byte
    RRF(FSR);
    RRF(S   );
    RRF(Q   );
  } while (--R);
  return S;
} // __MUL8X8(void)
//-----------------------------------------------------------------------
unsigned char __DIV8BY8(void)
{
  unsigned char ACCaLO @ FSR;
  unsigned char ACCbLO @ _q;
  unsigned char ACCcLO @ _r;
  unsigned char ACCdLO @ _s;
  unsigned char temp   @ _t;

  ACCdLO = WREG;
  temp = 8;
  ACCbLO = ACCcLO = 0;
  do
  {
    STATUS.C=0;
    RLF(ACCdLO);
    RLF(ACCcLO);
    if (ACCaLO <= ACCcLO)
    {
      ACCcLO -= ACCaLO;     // c-a into c
      STATUS.C = 1;         // shift a 1 into b (result)
    }
    RLF(ACCbLO);
  } while (--temp);         // loop until all bits checked

  FSR = ACCbLO;
  return ACCcLO;
} //  __DIV8X8
//-----------------------------------------------------------------------
unsigned long __LDIV(void)
{
  unsigned long ACCa     @ __longIX;
  unsigned long ACCb     @ __longAC;
  unsigned char ACCbLO   @ ACCb;
  unsigned char ACCbHI   @ ACCb+1;
  unsigned long ACCc     @ long_q;
  unsigned char ACCcLO   @ ACCc;
  unsigned char ACCcHI   @ ACCc+1;
  unsigned long ACCd     @ long_s;
  unsigned char ACCdLO   @ ACCd;
  unsigned char ACCdHI   @ ACCd+1;
  unsigned char temp     @ _u;

  temp = 16;
  ACCd = ACCb;
  ACCb = ACCc = 0;
  do
  {
    STATUS.C = 0;
    RLF(ACCdLO);
    RLF(ACCdHI);
    RLF(ACCcLO);
    RLF(ACCcHI);
    if (ACCc >= ACCa)
    {
      ACCc = ACCc - ACCa;
      STATUS.C = 1;
    }
    else
    {
      STATUS.C = 0;
    }
    RLF(ACCbLO);
    RLF(ACCbHI);
  }
  while (--temp);

 return ACCb;
} // __LDIV()
//-----------------------------------------------------------------------
unsigned long __RMOD(void)
{
  unsigned long ACCc     @ &long_q;

  return(ACCc);
}
//-----------------------------------------------------------------------

#pragma endlibrary
  
