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

  This simple program shows the execution sequence
  at RESET:

   1) The __STARTUP() function is executed if it
      exists in the user program. Use this to check
      the cause of the RESET condition from TO_ and
      PD_.
   2) Initializations of all global variables and
      local RAM string variables are carried out.
   3) The main() function is executed.
*/

#include <16c55.h>

// For compatibility with 17CXX
#if defined (__PIC16)
#define STATUS CPUSTA
#endif

unsigned int ui=5;
unsigned long ul = 0x1234;


void Dummy(void)
{
  char s[] = "Hello";  // Initialized before main()
  int x = -5;  // Initialized inside Dummy()
  NOP();
}

  
void main()
{
  char ch = '*';
  ui = ul & 0x00FF;
  CLRWDT();
}

/*
  The __STARTUP() function is executed on RESET before main().
  __STARTUP() is internally declared and hence needs not prototype.
*/

void __STARTUP(void)
{
  if (!STATUS.TO_ && STATUS.PD_)
    {
     // WDT time-out (not during SLEEP) action
    }
  if (STATUS.TO_ && !STATUS.PD_)
    {
     // MCLR_ wakeup from SLEEP action
    }
  if (STATUS.TO_ && STATUS.PD_)
    {
     // Power-up action
    }
}

