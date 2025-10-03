#pragma option v;
/*
   These routines may be adapted for any purpose when
   used with the MPC Code Development system.  No
   warranty is implied or given as to their usability
   for any purpose.

        (c) Copyright 1995

        Byte Craft Limited
        Waterloo, Ontario
        Canada N2J 4E4
        (519) 888-6911

        Sherif Abdel-Kader


  This example shows parameter passing to functions
  by 4 different methods:

  1) Passing through parameters by value:
  ---------------------------------------
    In this case RAM space is allocated for the
    parameters 'x' and 'y' hence their values are valid
    throughout the function. Changes to parameter 'x'
    inside the function do not affect the variable 'a'.

  2) Passing through variables by reference:
  ------------------------------------------
    Same as pass by value except that any changes to 'x'
    affect 'a' since the address of 'a' was passed to
    the function.

  3) Passing through W and FSR:
  -----------------------------
    In this case NO RAM space is allocated for the
    parameters; they are passed through FSR and W.
    If 2 parameters are to be passed then 'registerx' and
    'registerw' must be used RESPECTIVELY. This method
    saves RAM and produces shorter code but the values
    or WREG and FSR are volatile so they must be read
    at the very beginning of the function. Inside the
    function, WREG must be read before FSR. Also
    note that FSR on the PIC16C5x is only 5-7 bits wide.

  4) Passing through global variables:
  ------------------------------------
    Mutually exclusive functions can share the same
    variables used to pass their parameters. This
    method saves RAM space and retains parameter values
    throughout the functions. The functions, however,
    MUST be declared before they are called; you cannot
    use prototypes with them.
*/

#include <16C71.h>

#define GARBAGE1 0x55
#define GARBAGE2 0xAA

// 1,2) Passing through variables, by value or reference
int AddByVal(int x, int y);        // By value
int AddByRef(int near *x, int y);  // By reference

// 3) Passing through W and FSR
void WriteDevice(registerx Addr, registerw Data);

//  Passing in W, temporary storing in FSR
//  Good when parameter not used at once.
void WritePlusOne(registerx num)
{
 num++;
 TRISB = 0x00;
 PORTB = num;
}
// 4) Using the mutually-exclusive approach
int x,y;        // Global variables to be shared
                // between AddEx() and SubEx()
int AddEx(x,y)
{
 return(x+y);
}

int SubEx(x,y)
{
 return(x-y);
}

void main()
{
  int a, b, c;

  a = 5;
  b = 3;

  c = AddByVal(a,b);     // 'a' is passed by value

  c = AddByRef(&a,b);    // 'a' is passed by reference

  WriteDevice(a,b);      // a and b are passed in W & FSR

  WritePlusOne(a);       // W then FSR

  c = AddEx(a,b);        // Passed through the ..
  c = SubEx(a,b);        // global variables x and y.
}

int AddByVal(int x, int y)
{
 x = x+1;
 FSR = GARBAGE1;    // In this function we can
 WREG = GARBAGE2;   // freely corrupt W and FSR
 return(x+y);
}

int AddByRef(int near *x, int y)
{
 *x = *x + 1;    // 'a' is incremented!
 return(*x+y);
}

void WriteDevice(registerx Addr, registerw Data)
{
    PORTB = Data;  // Must reference this first!
    PORTA = Addr;
}


