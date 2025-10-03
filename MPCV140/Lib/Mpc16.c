#pragma library
#pragma option +l;

/**********************************************************************
   Multiply, Divide and Modulus routines for the MPC
   Code Development System.  These routines are used by
   the compiler as part of the MPC16.LIB library.

   Version 1.20

        (c) Copyright 1999

        Byte Craft Limited
        Waterloo, Ontario
        Canada N2J 4E4
        (519) 888-6911

        Walter Banks

Revision history
----------------
V1.20  SAK   Changed return of results to standard C format
             General code cleanup
             Added 32-bit result support to MUL16x16
             Changed WREG to WReg
             Changed __LDIV to clear carry if condition is false in if()
V1.21  AL    Fixed __MUL16x16, now handles a carry in __HiWord
***********************************************************************/

//----------------------------------------------------------------------
void __MUL16x16(void)
{
  unsigned char R0 @ _t;
  unsigned char R1 @ _u;
#if defined(__HiWord)
  unsigned char R2 @ __HiWord;
  unsigned char R3 @ __HiWord+1;
#endif
  
  R0 = *(&__longAC) * *(&__longIX);
  R1 = FSR0;
  R1 += (*(&__longAC+1) * (*(&__longIX  )));
#if defined(__HiWord)
  R2 = (ALUSTA & 0x01) + FSR0;
#endif
  R1 += (*(&__longAC  ) * (*(&__longIX+1)));
#if defined(__HiWord)
  R2 += ((ALUSTA & 0x01) + FSR0);
  *(&__longAC)=(ALUSTA & 0x01);
  R2 += (*(&__longAC+1) * (*(&__longIX+1)));
  R3 = (ALUSTA & 0x01) + FSR0 + *(&__longAC);
#endif
  FSR0 = R1;
  WReg = R0;
} // __MUL16x16()
//----------------------------------------------------------------------
unsigned char __MUL8x8(void)
{
  bits          R @ _r;
  bits          Q @ _q;
  unsigned char S @ _s;

  Q = WReg;
  WReg = FSR0;
  FSR0 = S = R = 0;
  R.3 = 1;
  do
  {
    ALUSTA.C  = 0 ;
    if (Q.0 == 1)
      FSR0 += WReg;
    RRCF(FSR0);
    RRCF(S   );
    RRCF(Q   );
  } while (--R);
  return S;
} // __MUL8X8(void)
//----------------------------------------------------------------------
unsigned char __DIV8BY8(void)
{
  unsigned char ACCaLO @ FSR0;
  unsigned char ACCbLO @ _q;
  unsigned char ACCcLO @ _r;
  unsigned char ACCdLO @ _s;
  unsigned char temp   @ _t;

  ACCdLO = WReg;

  temp = 8;        // for 8 shifts
  ACCbLO = ACCcLO = 0;
  do
  {
    ALUSTA.C=0;
    RLF(ACCdLO);
    RLF(ACCcLO);
    if (ACCaLO <= ACCcLO)
    {
      ACCcLO -= ACCaLO;
      ALUSTA.C = 1;
    }
    RLF(ACCbLO);
  } while (--temp);     // loop until all bits checked

  FSR0 = ACCbLO;
  return ACCcLO;
} //  __DIV8X8
//----------------------------------------------------------------------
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
    ALUSTA.C = 0;
    RLCF(ACCdLO);
    RLCF(ACCdHI);
    RLCF(ACCcLO);
    RLCF(ACCcHI);
    if (ACCc >= ACCa)
    {
      ACCc = ACCc - ACCa;
      ALUSTA.C = 1;
    }
    else
    {
      ALUSTA.C = 0;
    }
    RLCF(ACCbLO);
    RLCF(ACCbHI);
  } while (--temp);

  return ACCb;
} // __LDIV()
//----------------------------------------------------------------------
unsigned long __RMOD(void)
{
  unsigned long ACCc     @ &long_q;

  return(ACCc);
}
//----------------------------------------------------------------------

#pragma endlibrary
  
