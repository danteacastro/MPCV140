/*----- fpoint.h -----*/
/*
  Date Created: 10 June 1996
  Author: Kevin A. Kotlarski
          University of Virginia
          Center for Semicustom Integrated Systems
  Program Name: fpoint.h
  Description: This program works as an interface between Microchip's
               Floating Point libraries (AN575) and Bytecraft's
               MPC compiler.

  Date Last Modified: 14 June 1996
*/

#define AARGB3 0x1C   // AARGB3 and BARGB3 as defined in math17.inc
#define BARGB3 0x23

char ar[5] @ AARGB3;  // A register
                      // ar[0]=AARGB3, ar[1]=AARGB2 ... ar[4]=AEXP
char br[5] @ BARGB3;  // B register
                      // br[0]=BARGB3, br[1]=BARGB2 ... br[4]=BEXP

// Function declarations for floating point routines of fp32.a17
// The memory locations correspond to assembling the file fplib.asm
void FPA32 (void)   @ 0x0E87;
void FPS32 (void)   @ 0x0E86;
void FPM32 (void)   @ 0x0AF0;
void FPD32 (void)   @ 0x0B68;
void FLO3232 (void) @ 0x08BE;
void INT3232 (void) @ 0x0A15;

// floada(x) and floadb(x) load a floating point number stored in
// the array x[] into the A register or B register, respectively.
#define floada(x) ar[4]=x[0]; ar[3]=x[1]; ar[2]=x[2]; ar[1]=x[3];
#define floadb(x) br[4]=x[0]; br[3]=x[1]; br[2]=x[2]; br[1]=x[3];

// fstore(x) stores the floating point result from AEXP and AARG
// into the array x[]
#define fstore(x) x[3]=ar[1]; x[2]=ar[2]; x[1]=ar[3]; x[0]=ar[4];

// istore(x) stores the integer result from AARG into the array x[]
#define istore(x) x[0]=ar[3]; x[1]=ar[2]; x[2]=ar[1]; x[3]=ar[0];

// itof(x) first loads the 32-bit integer stored in x[] into AARG, then
// calls the integer to float conversion routine, FLO3232().
#define itof(x)   ar[3]=x[0]; ar[2]=x[1]; ar[1]=x[2]; ar[0]=x[3]; FLO3232();

// ftoi(x) first loads the floating point number stored in x[] into
// AEXP and AARG,  then call the float to integer conversion routine.
#define ftoi(x)   ar[4]=x[0]; ar[3]=x[1]; ar[2]=x[2]; ar[1]=x[3]; INT3232();

// The following four routines first load the floating point number
// stored in x[] into BEXP and BARG, and then performs its defined
// operation with the contents of AEXP and AARG.
#define fadd(x)   br[4]=x[0]; br[3]=x[1]; br[2]=x[2]; br[1]=x[3]; FPA32();
#define fsub(x)   br[4]=x[0]; br[3]=x[1]; br[2]=x[2]; br[1]=x[3]; FPS32();
#define fmul(x)   br[4]=x[0]; br[3]=x[1]; br[2]=x[2]; br[1]=x[3]; FPM32();
#define fdiv(x)   br[4]=x[0]; br[3]=x[1]; br[2]=x[2]; br[1]=x[3]; FPD32();
