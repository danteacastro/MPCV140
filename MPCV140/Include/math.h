//#pragma option -l;
#ifndef __MATH_H
#define __MATH_H
/*
        MPC Code Development System
        Header file for math library       V1.20

                        MATH.H

        (c) Copyright 1995   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

Revision History
----------------

SAK  Jul 11,96  Added support for BCLINK
*/

// Variables used by the math library

#ifdef LINKER  /* We are using the linker */
#define EXTERN extern
#else
#define EXTERN
#endif

EXTERN unsigned long   long_q;
EXTERN unsigned long   long_s;

EXTERN unsigned char  _q      @long_q;
EXTERN unsigned char  _r      @long_q+1;
EXTERN unsigned char  _s      @long_s;
EXTERN unsigned char  _t      @long_s+1;
EXTERN unsigned char  _u;


#endif

//#pragma option +l;

