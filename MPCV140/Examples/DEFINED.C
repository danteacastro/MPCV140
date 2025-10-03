#if defined(__MPC)  // Compile this code only if using MPC

/************** Specify peripherals/memory size **************/
#define Need_8K
//#define Need_A2D
#define Need_33_IO  /* if not #defined, 22 I/O's will do */

/************** Select appropriate PIC for Specs *************/
/* 17C44 has 8K, 33 I/O's, but no A/D */
#if defined(Need_8K) && !defined(Need_A2D) && defined(Need_33_IO)
#include <17C44.h>

/* 74 has A/D and 33 I/O's */
#elif defined(Need_A2D) && defined(Need_33_IO)
#include <16C74.h>

/* 73 has A/D and 22 I/O's */
#elif defined(Need_A2D) && !defined(Need_33_IO)
#include <16C73.h>

/* If conflicting or incomplete specifications, generate error */
#else
#error Conflicting or incomplete specifications
#endif


/*************************************************************/
/*  defined() used with compiler variables identifying code */
#if defined(__PIC16)  /* 17Cxx PICs use DDRx for data direction */
#define DataDir(port) DDR##port
#else                 /* 16Cxx PICs use the name TRISx */
#define DataDir(port) TRIS##port
#endif

#define Set_IO_Pins(port,direction) DataDir(port) = direction
void main()
{
 Set_IO_Pins(B,0x00); /* RB<0:7> all outputs */
#if defined(PORTD)    /* defined() used with 'portrw' */
 Set_IO_Pins(D,0x1F); /* RD<0:4> inputs, RD<5:7> outputs */
#endif
 
 /* Rest of program */
}

#endif  /* compiled for __MPC */

