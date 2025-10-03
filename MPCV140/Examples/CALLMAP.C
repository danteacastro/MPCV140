#pragma option v;
#include <16C61.H>
#pragma option CallMap;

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

  This example shows the use of the CallMap directive.
  It displays the call tree of the program at the end
  of the listing file. The tree starts at the root
  level (main()) and shows function calls and their
  respective levels. Functions that don't call one
  another will appear in different branches of the
  tree (for example, level2a() and level2b()). Using
  this information, one can reuse the RAM locations
  for local variables across these functions.
*/

unsigned int Scratch0, Scratch1;

void level4()
{

}
void level3()
{
 level4();

}
void level2a()
{
  int  y @ Scratch0;
  char d @ Scratch1;

  level3();
}

void level2b()
{
  int  x @ Scratch0;
  char c @ Scratch1;

  level3();
}

void level1a()
{

  level2a();
  level2b();
}

void level1b()
{
 level2a();

}
void main()
{
 level1a();
 level1b();
}

