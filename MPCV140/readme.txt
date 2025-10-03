
                         MPC Version 1.40

                     Features and Documentation








Sales Information and Customer Support:
                                          Byte Craft Limited
                                          421 King St. North
                                           Waterloo, Ontario
                                             Canada  N2J 4E4

                             Telephone:       (519) 888-6911
                                   FAX:       (519) 746-6751
                              Support: support@bytecraft.com
                                 Email:   info@bytecraft.com





Copyright 2000 Byte Craft Limited

Licensed Material. All rights Reserved.
The BCLINK and  MPC programs and all documentation of these
programs are protected by copyrights.  No part of this
publication may be reproduced, stored in a retrieval system,
or transmitted in any form or by any means including
electronic, mechanical, photocopying, recording or otherwise
without the prior written permission of Byte Craft Limited.



                                               July 2000
Table of Contents


1. NEW FEATURES IN MPC V1.40

2. NEW FEATURES IN MPC V1.31

 2.1 BCLINK LINKER

 2.2 NAMED ADDRESS SPACE
 2.2.1 VARIABLE DECLARATION RAM ALLOCATION ORDER

 2.3 BCDIRECT SUPPORT

 2.4 ENVIRONMENT VARIABLE SUPPORT: LIB AND INCLUDE

 2.5 _ _FILE_ _ ANSI CHANGE

 2.6  WARNINGS AND ERROR MESSAGES

 2.7  NEW #PRAGMA DIRECTIVES

 2.8  NEW MACRO OPERATOR

 2.9  SUPPORT FOR STATIC

 2.10 LIBRARY OBJECTS CALLED DIRECTLY FROM MPC

 2.11 HEADER FILES
  2.11.1 NEW SPACE SAVING CONSTANT: NOLONG
  2.11.2 NEW MEMORY SIZE SPECIFICATION: MAXROM

 2.12 INTERRUPT SUPPORT MACROS

 2.13 LIBRARIES

 2.14 32-BIT RESULT IN 16-BY-16 MULTIPLY ROUTINES

 2.15 MPC ON HP-UX, SUN SPARC AND NEC-PC

 2.16 MPC AND MPLAB

 2.17 MPC SUPPORT FOR 8K 14BIT PARTS

3. DOCUMENTATION CHANGES
 
 3.1 LOCATING FUNCTIONS AT FIXED ADDRESSES
 
 3.2 USING THE DEFINED() FUNCTION
 
 3.3 POINTER DECLARATION
 
 3.4 DATA TYPE DECLARATION

4. DEVELOPMENT HINTS
 
 4.1 17CXX CODE AND DATA RESTRICTIONS
 
 4.2 LONG POINTERS
 
 4.3 CONSTANT ROM ARRAYS AND FAR POINTERS
 
 4.4 PREPROCESSOR RESTRICTIONS
 
 4.5 MACRO ASSEMBLER RESTRICTIONS
 
 4.6 STRUCTURE RESTRICTIONS
 
 4.7 MISCELLANEOUS RESTRICTIONS

5. LIBRARIES
 
 5.1 MATH LIBRARY
 
 5.2 PERIPHERAL LIBRARY
 
 5.3 PIC16C5X LIBRARY REFERENCE
 5.3.1 DELAY LIBRARY FOR 16C5X
 
 5.4 PIC16CXX LIBRARY REFERENCE
 5.4.1 DELAY LIBRARY FOR 16CXX
 
 5.5 ASYNCHRONOUS SERIAL COMMUNICATION FOR PIC16C73/74
 5.5.1 MACROS DEFINED IN SER14.H:
 
 5.6 DATA EEPROM LIBRARY FOR PIC16C84
 
 5.7 USING THE 4 CHANNEL A/D

 5.8 USING THE 8-CHANNEL A/D
 
 5.9 PIC17CXX LIBRARY REFERENCE
 5.9.1 DELAY LIBRARY FOR 17CXX:
 5.9.2 17CXX ASYNCHRONOUS SERIAL COMMUNICATIONS

6. BCLINK LINKER

 6.1 LINKING MATH ROUTINES
 6.1.1 TEMPORARY VARIABLES

 6.2 LINKING PROGRAM MODULES
 6.2.1 METHOD I: LINKING FILES
 6.2.2 METHOD II: CREATING AND LINKING LIBRARIES

 6.3 LINKER COMMAND FILES
 6.3.1 LINKER COMMAND FILE REQUIREMENTS
 6.3.2 LINKER COMMAND FILE OPTIONS

 6.4 LINKER COMMANDS

 6.5 SAMPLE LINKER COMMAND FILE

 6.6 LINKER BATCH FILE

 6.7 SAMPLE PROJECT LINK

 6.8 MAP FILE FORMAT

 6.9 LINKER ERRORS

7. LIMITATIONS
 7.1 RAM pointers on 16 bit cores

 
1.   New Features in MPC V1.40
==============================

The following sections describe new features added to the
MPC Code Development System since V1.31.

MPC V1.40 supports address alias declarations for variables
and ports. Many of the Microchip parts have address aliases.
Address aliases allow memory accesses without the need to
fully set memory management control bits. The MPC compiler
compares the current memory management settings with those
that must be enabled and generates the minimum number of
instructions.

RAM aliases are declared with a variation of the #pragma
directive that specifies more than one starting address:

     #pragma memory RAM name [size] @ 0x28,0x128;

This tells the MPC compiler that RAM located at 0x28 can
also be accessed as RAM starting at location 0x128.

Variables can be declared in a similar way:

     char xyz @ 0x20,0x120;

This tells MPC that xyz is located at both 0x20 and 0x120.
The compiler can choose to access xyz at either address.

Ports can also be declared with multiple addresses:

     #pragma portrw FSR @ 0x04,0x84,0x104,0x184;

This is a port declaration for the FSR which can be found
at 4 different physical addresses.


2.   New Features in MPC V1.31
==============================

The following sections describe new features added to the
MPC Code Development System since V1.20b.


2.1  BCLINK Linker

BCLINK is a software development tool designed to increase
the convenience, flexibility, and efficiency of your Byte
Craft Limited MPC Code Development System. BCLINK allows for
the linking of object modules compiled with the MPC Code
Development System.
Use BCLINK to link prepared object modules together and
build an executable program. Object files containing
functions commonly used in projects can be created and
linked into individual projects by using BCLINK. See the
section 6. BCLINK Linker for complete documentation.


2.2  Named Address Space

Named address space allows developers to group variables
within an application. You can specify as many as 15 named
address spaces using the #pragma memory RAM directive. An
optional address field, addressname, has been added to the
#pragma memory directive. Syntax for the directive is now:

     #pragma memory RAM <addressname> [size] @ location;

The address field is a superset of existing syntax;
therefore, previously written application code will compile
without any source changes.

For example, on the PIC16C57 the locations 0x09 to 0x0F can
be defined as an address space of name register. The
advantage of using this section of RAM is that it does not
require bank switching instruction for access. Variables
located in this area are accessible at all times. Therefore,
it is a logical location for the user to allocate variables
used in timing-critical sections of code to avoid the
overhead of bank switching instructions. Variables are
declared in this location by declaring them as follows:
  unsigned int register i, j, k;

The compiler allocates these variables in the unbanked
section of RAM. If MPC runs out of space in the named space
and you try to allocate additional named space variables, it
issues a warning message. If unnamed RAM space is full and
you declare normal variables, MPC will start using the named
space for these variables. Please refer to the example
NAMEADDR.C. The header file named 16C57N.H, used in the
example NAMEADDR.C, uses named address space on the
PIC16C57. Also, in the 17C43.H and 17C44.H and their
variants, RAM bank 0 is declared with the name bank0 and
bank 1 with the name bank1. This allows you to specify that
certain data must go in bank0. Unnamed data will go to bank
0 until it is full, then it will go to bank 1.


2.2.1     Variable Declaration RAM Allocation Order

MPC has a specific RAM allocation order for variable
declarations:

Regular .    Search for space in general, unnamed
Declarations address space

        .    Search named address space in order of
             first declaration of each different name

Named   .    Search specified named address space.  If
Declarations space is not found, generate a warning messages

        .    Search for space in general, unnamed
             address space

        .    Search remaining named address spaces in
             order of first declaration of each different
             name


2.3  BCdirect Support

The MPC compiler supports direct communication to debug
environments. Embedded BCdirect commands can be used to pre-
set breakpoints, pass set up information, and embed print
and log statements without impacting generated code.
BCdirect information is passed as messages in the .COD file.


2.4  Environment Variable Support: LIB and INCLUDE

The environment variables LIB and  INCLUDE  can be used to
specify the paths for the library and include file
directories.


2.5  _ _FILE_ _ ANSI Change

_ _FILE_ _ returns the currently open file, instead of the main
.C source file.


2.6 Warnings and Error Messages

1) When inline assembly code is used, the compiler issues
   a warning if you try to access a variable in a register bank
   other than bank 0. A warning is issued if you make a
   CALL or GOTO to a location in page 1. This serves as a
   reminder to the users to set the appropriate page or bank
   bit. To suppress this warning AND the operand with an
   appropriate mask. For example, to suppress the warning when
   accessing the TRISB register on 14 bit core PICs use: MOVWF
   TRISB&0x7F. To suppress the warning when calling a function
   in page 1 on 14 bit core PICs use: CALL FuncName&0x7FFF. For
   the 12-bit core PICs use the mask 0x1F for RAM access and
   0x1FF for function calls.

2) In the event that you have an opening brace or comment,
   the compiler gives an error at the end of your source file
   or the beginning line of the math library.

3) Warning message when space in desired named address
   space is not available.

4) Error Message for declaration of overlapping named RAM
   space from different declarations.

5) Error Message when number of different named address
   spaces exceeds 15


2.7  New #pragma Directives

#pragma option BLON

Turns on forward bank select optimization. #pragma option BLON
is the default setting. If this option is used in source code
it should be positioned just prior to the beginning of a function.

#pragma option BLOFF

Turns off forward bank select optimization. This option should
be positioned just prior to the beginning of a function.


#pragma _ _CONFIG @ Location = Value

Allows the user to set the configuration fuses inside his
source program. For example,  #pragma _ _CONFIG @ 0x2007 =
0x03F;. Please refer to CONFIG.C on the distribution disk.


#pragma option CallMap

This option displays a call tree for the functions in your
program. It can be used to detect mutually exclusive
functions so that local variables can be reused. Please
refer to the example CALLMAP.C on the distribution disk.


#pragma option RAMMAP;

This option is now on by default. It graphically displays
RAM usage at the end of the listing file.



2.8  New Macro Operator

MPC now supports the ## operator for macro concatenation.
For example:
          #define DataDir(port) TRIS##port
When DataDir(B) is called it expands to  TRISB. See DEFINED.C
for an example on using macro concatenation.


2.9 Support for static

MPC supports the ANSI standard uses for the static storage
class modifier:

1) When variables are declared and initialized at the same
   time, the compiler generates code to load the variables with
   the values. For static local variables, this is only done
   once at the beginning of the program. Further calls to the
   function do not reinitialise the variables, thus preserving
   their values. Please refer to the example STATIC.C.

2) When used with the linker, it limits the scope of
   global variables to the module in which it is declared. For
   more information, please refer to section 6. BCLINK Linker.


2.10  Library Objects Called Directly from MPC

The MPC compiler can recognise object files and objects can
be included by the MPC compiler even in absolute code
generation mode. This is very useful when generating
standard project libraries.
This can be done as follows:

1)   Compile the library to object. For example, to compile
     the math library for the 14-bit core you would use the
     command: MPC MPC14.LIB +o
2)   Move the MPC14.LIB in C source code to a safe place.
3)   Rename MPC14.OBJ to MPC14.LIB.
4)   The compiler can now use the pre-compiled library
     instead of the C source code library.
5)   The same procedure works for user libraries that are
     included at the end of the user program.

  Note:

  All #include directives which include a library in object
  form must be the final lines in your source code program.
  This is necessary in order to ensure that only the functions
  actually called in your source program are included from
  the library.

  The library must also be compiled with the same version of
  MPC that is used to compile the user program. Otherwise
  you will get an error message from MPC.


2.11  Header Files

As new devices are introduced by Microchip, header files for
these new devices are available from Byte Craft's  support
and shipped with new updates to registered customers. The
header files for the 16C6x/7x/8x and 17Cxx have been
updated to include macros for context saving and restoring.
These macros are SaveContext and RestoreContext and they are
to be called at the start and end of interrupt service
routines _ _INT(). Please  refer to the examples  ISR*.C on
the distribution disk.


2.11.1     New Space Saving Constant: NOLONG

The 16/C6x/7x/8x and 17Cxx header files now recognize a new
#define constant NOLONG. If there are no long variables in
your program use the directive #define NOLONG before
including the processor header file. This will prevent the
compiler from allocating space for  _ _longAC, _ _longIX,
temp_longAC and temp_longIX which will save 8 bytes of RAM.
It will also reduce the size of the SaveContext and
RestoreContext macros mentioned above.


2.11.2     New Memory Size Specification: MAXROM

The #define MAXROM specifies the program memory size. It can
be used when a portion of program code is allocated at a
specific memory location using the #pragma memory ROM
directive. The example below locates func1() at address 0x20
and also ensures that the program does not go beyond the
memory limit.
  #pragma memory ROM[MAXROM - 0x20] @ 0x20;
  void func1(int i)
  {
  }


2.12  Interrupt support macros

All header files now contain two macros: SaveContext and
RestoreContext. Use these macros as shown in the examples
ISR16Cxx.C, and ISR17Cxx.C on the distribution disk.

Note:

  If you have code written for a PIC with 4K of program
  memory and are using the new header files provided with
  this release, you must add the SaveContext macro at the
  beginning of your _ _INT().


2.13 Libraries

Library functions have been added to support delays for
16C5x, delays for 16Cxx, asynchronous serial communication
for PIC16C73/74, data EEPROM for PIC16C84, the 4 Channel
A/D, the 8-channel A/D, delays for 17Cxx, and asynchronous
serial communications for 17Cxx.


2.14  32-bit Result in 16-by-16 Multiply Routines

The user can now optionally decide if the math library
should calculate the high word of a 16-by-16 multiply
result. This can be done by declaring the unsigned long
variable _ _HiWord. After the multiply operation, this
variable will contain the high word of the result. Please
refer to the example MUL32.C on the distribution disk.


2.15 MPC on HP-UX, SUN SPARC and NEC-PC

The MPC compiler is now available for the HP 700 series under HP-
UX and for the SUN  SPARC under either Solaris or SUN-OS.
There is also a version of the MPC compiler available to run
on the NEC-PC development platform.


2.16  MPC and MPLAB

MPC is compatible with Microchip's MPLAB development
environment. It works with the MPLAB-SIM simulator and the
PICMASTER emulator system. To configure MPLAB to work with
MPC:

1)   Make sure MPC.EXE is in your DOS PATH or in the same directory as MPLAB
2)   Start MPLAB and open the Project menu
3)   Select the item Add/Modify Compiler
4)   In the dialog box that appears click the Compilers radio button
5)   Under the Command Line click the down arrow and select MPC
6)   The Compiler Name field should now read Byte Craft MPC
7)   You can now edit, recompile, and simulate your MPC programs from
     within MPLAB
8)   To enable C source-level debugging with MPC, the first
     line of your program must be:  #pragma option v;

2.17 MPC SUPPORT FOR 8K 14BIT PARTS
MPC V1.31 supports all of the new Microchip PIC parts. The biggest
change has been the added support for the 14 Bit parts which can
now access 8K instructions in ROM. Compiler support for these parts
is automatic when using these parts. (16C66,16C67, 16C76,16C77)

3.   Documentation Changes
==========================

These changes apply to the MPC User Manual v1.2.

3.1  Locating Functions at Fixed Addresses

Page 43 in the manual shows an incorrect method for locating
functions at a fixed address using the @ operator. The @
operator is used to fix variables in memory and to define
the address of functions fixed in external ROM. Please use
the #pragma memory method described in section 1.11.2 New
Memory Size Specification: MAXROM to fix a function in
program memory.


3.2  Using the defined() function

Page 45 mentions that parenthesis are not needed with the
defined() function. This is not true.


3.3  Pointer declaration

Page 82 states that _near and _far can be used to declare a
pointer. The compiler does not recognize the types _near and
_far, only near and far.


3.4  Data Type Declaration

On page 88 the comment next to the declaration long b in the
example should read /* 16-bit word, LOW byte first */


4.   Development Hints
======================

The following sections cover development hints and compiler
restrictions.

4.1  17Cxx Code and Data Restrictions

1) The maximum program size supported by MPC is 32K. This
   includes code and data stored in program memory.

2) If ROM arrays are accessed with pointers, the address
   of the array must be masked with 0x7FFF. For example:
     const char Str[] = "Hello";
     char near *p;
     p = Str & 0x7FFF;

3) You can use bank 1 to store variables. However,
   pointers can only point to objects in bank 0. Declare
   variables in bank 0 by using:
     int bank0 var_name; /* force variable in bank 0 */
     int *ptr;           /* pointer can be anywhere */
     ptr = &var_name;    /* works without problems */
   For more information, please refer to section 1.6 Named
   Address Space.

4) If code size is greater than 8K, variables should not
   be initialized in their declaration. Instead of the
   statement   int x=0x12;, use the declaration statement int x;
   followed by the initialization statement x=0x12;.


4.2  Long Pointers

The following are not supported with long pointers:

1) Array-style access syntax, such as l = p[i]; (assuming
   the declaration long *p;)
2) Pointer dereference with an offset, such as l = *(p+1);
3) Comparing data dereferenced by pointers to other data,
   such as if (l > *p) {}


4.3  Constant ROM Arrays and Far Pointers

1) In general, due to the fact that data stored in program
   memory is accessed as code, you should try to use simple
   expressions to read data. This ensures correct and optimal
   code generation. It is best to read data from ROM into a
   temporary variable before performing an operation on the
   data.

2) Constant strings should be declared as arrays not
   pointers. Use: const char Msg[]="Hello World \r\n";  instead
   of: const char *Msg="Hello World \r\n";

3) On 12-bit core PICs such as the 16C5x and 12Cxx
   families, only integer and character ROM arrays are
   supported. Long ROM arrays are not supported.

4) On 16-bit core PICs such as the 17Cxx, reading ROM
   arrays must be done using simple expressions such as: y =
   x[i]; instead of the unsupported y = x[i+1];.

5) Passing a ROM array to a function, such as passing a
   ROM string to puts(), can be done by declaring the argument
   to the function as a far pointer. If you are passing a RAM
   array, use a near pointer. The compiler assumes that
   pointers are far by default when they appear in function
   arguments. This is not supported on 12-bit core PIC devices.

6) When reading contents referenced by a far pointer use
   only the simplest form. For example:
     void puts(char far *p)
     {
       char ch;
       ch = *p;
       while(ch = *p)  /* do not post-increment here */
       { if (ch=='\0') /* check for null-termination */
           break;
         putchar(ch);
         p++;   /* increment pointer here */
       }
     }


4.4  Preprocessor Restrictions

1) Using #ifdef, #else, and #endif in the middle of C
   control structures is not fully supported. Limitations
   include before an else statement or in the middle of a
   switch..case structure.

2) Using #asm(); in a macro definition terminates the
   expression since the semicolon acts as a comment.


4.5  Macro Assembler Restrictions

1) Only a subset of MPASM directives are supported in the
   built-in MPC assembler.

2) The default radix is hexadecimal. The assembler does
   not support the d suffix to represent decimal numbers. If
   you wish to use decimal numbers, change the default radix to
   decimal using RADIX DEC then represent hexadecimal numbers
   using the 0x prefix.

3) Nested conditional assembler directives such as IF, ELSE,
   and ENDIF are not supported.


4.6  Structure Restrictions

1) Members of structures must have unique names. Two
   structures with the same member names will give a compile
   error.

2) Arrays are allowed as members of structures but
   obtaining the address of a single element of the array, as
   in  &struct_name.array_name[element], is not supported.

3) Pointers are allowed as members of structures. They can
   be accessed as pointers but not as arrays. For example:
     *(struct_name.ptr_name + offset) = value;  // works, but
     struct_name.ptr_name[offset] = value;      // does not work

4) Range checking on structures is not strict. The
   compiler allows one struct member to be used with another
   structure. The member name simply translates into an offset
   into the structure.


4.7  Miscellaneous Restrictions

1) On new 16C923 and 16C924 devices bank bits must be set
   to access registers in banks 2 and 3. The following macro
   will switch banks:
     #define GotoBank(x) {STATUS=(STATUS&0x1F) | (x<<5);}

   For example:
     GotoBank(3);
     TRISG = 0x00;

2) In the MPC opening screen you cannot rename the hex
   dump file names .HXH/.HXL when using Intel hex split format.

3) In assembler macros, the address of the first
   instruction is doubled in the listing file. The address in
   the hex dump file is correct.


5.   Libraries
==============

The MPC library contains two main sets of libraries: the
math library and the peripheral libraries.


5.1  Math Library

The math library functions are included automatically if the
user performs any multiply, divide or modulus operations on
8 or 16 bit variables. Inclusion of the functions is
completely transparent to the user. Only the functions that
are needed are compiled and included in the user program.
The header file MATH.H must be included if any of these math
operations are performed.

  Note:
  If a 16 by 16 multiply operation is performed with the
  intention of obtaining a 32-bit result, declare an
  unsigned long variable called _ _HighWord. After the
  operation this variable will contain the high word of
  the product.


5.2  Peripheral Library

Peripheral libraries are groups of functions that enable the
user to use certain peripherals on the microcontrollers.
These functions must be explicitly called by the user and
the appropriate header file must be included. The libraries
may be included at the end of the program that uses them or
linked together with that module. For more information on
linking libraries with your source code, please refer to
section 6. BCLINK Linker.


5.3  PIC16C5x Library Reference

The following sections describe the library functions
available for the PIC16C5x.


5.3.1     Delay Library for 16C5x

This library has delay functions for various clock
frequencies. The header file DELAY12.H must be included to
use this library. Please refer to the example DELAY12.C for
the usage of these functions.
A typical delay function, for example Delay_Ms_20MHz(), has
the following characteristics
Delay_Ms_20MHz()
  Function  Delays for a number of milliseconds on a
            20MHz clock
  Syntax    Delay_Ms_20MHz(registerw delay);
 Return     None
  value
  Remarks   delay is the duration of the delay in
            milliseconds
Delay functions are also included for:
1)   Millisecond delays with 16 MHz, 8 MHz, 4 MHz, 2MHz, and
  1MHz clocks
2)   Microsecond delays with 20 MHz, and 16MHz clocks
3)   10 microsecond delays on 8 MHz, 4 MHz, and 2 MHz clocks


5.4  PIC16Cxx Library Reference

The following sections describe the library functions
available for the PIC16Cxx.

5.4.1     Delay Library for 16Cxx

This library has delay functions for various clock
frequencies. The header file DELAY14.H must be included to
use this library. Please refer to the example DELAY14.C for
the usage of these functions.
A typical delay function, for example Delay_Ms_20MHz(), has
the following characteristics
Delay_Ms_20MHz()
  Function     Delays for a number of milliseconds on a
              20MHz clock.
  Syntax      Delay_Ms_20MHz(registerw delay);
  Return      None
  value
  Remarks     delay is the duration of the delay in
              milliseconds
Delay functions are also included for:
1)   Millisecond delays with 16 MHz, 8 MHz, 4 MHz, 2MHz, and
  1MHz clocks
2)   Microsecond delays with 20 MHz, and 16MHz clocks
3)   10 microsecond delays on 8 MHz, 4 MHz, and 2 MHz clocks


5.5  Asynchronous Serial communication for PIC16C73/74

This serial communications library is for the PIC16xx that
have a built-in USARTs. It consists of three functions. The
header file <SER14.H> must be included in the program. If
parity is to be used the user must insert one of the
following define statements BEFORE including SER14.H:
#define ODD_PARITY or #define EVEN_PARITY
  Note:
  The library declares one variable Ser_Status if no
  parity is used. If odd or even parity is used two
  additional internal variables are declared.

Setup_Async_Mode()
  Function   Enables serial port, sets it in
             asynchronous mode and sets the baud rate
             generator
  Syntax     void Setup_Async_Mode(registerw
             SPBRG_value);
  Return     None
  value
  Remarks    Setup_Async_Mode() uses 8 bit transmission
             if no parity is required. If parity is
             used the transmission mode is 9 bit.
             SPBRG_value is the value required by the
             baud rate generator to generate the
             appropriate baud rate for communications.
             SPBRG_value for a given baud rate and
             clock frequency, ClkFreq, can be computed
             as:
                  SPBRG_value =
                  ((10*ClkFreq/(4*Baud))+5)/10-1

Transmit()
  Function    Transmits a character via the asynchronous
              serial port
  Syntax      void Transmit(registerw SerOutData);
  Return      None
  value
  Remarks     SerOutData is the character to be
              transmitted via the asynchronous serial
              port. The Sent flag is set indicating that
              the character has been placed in the
              transmission buffer. If ODD_PARITY or
              EVEN_PARITY is defined, Transmit()
              generates parity for the character to be
              sent and sends it as the 9th bit.

Receive()
  Function    Receives a character from the asynchronous
              serial port.
  Syntax      char Receive(void);
  Return      Returns the received character
  value
  Remarks     The Received flag indicates that character
              has been removed from the receive buffer.
              If ODD_PARITY or EVEN_PARITY is defined,
              Receive() generates parity for the
              received character and compares it with
              the received parity. If there is mismatch
              the Parity_Err flag is set.


5.5.1     Macros defined in SER14.H:

  Macro           Action
  Set_Async_Mode  Sets USART in asynchronous mode.
  Set_8bit_Tx     Sets transmission mode to 8-bits.
  Set_9bit_Tx     Sets transmission mode to 9 bits
  Enable_Tx       Enables transmission from USART
  Set_Serial_Pins Puts RA4, RA5 in serial comm. mode
  Set_RA4_RA5     Puts RA4, RA5 in general I/O mode
  Set_8bit_Rx     Sets reception mode to 8-bits
  Set_9bit_Rx     Sets reception mode to 9-bits
  Char_Rxd        TRUE when a character is received
  Char_Txd        TRUE when a character is transmitted
  Enable_Tx_Int   Enable transmission interrupt
  Enable_Rx_Int   Enable reception nterrupt
  Disable_Rx_Int  Disable reception interrupt
  Disable_Tx_Int  Disable transmission interrupt

Please refer to the example SER74.C on the distribution
disk.


5.6  Data EEPROM Library for PIC16C84

These two library routines are for the PIC16C84. They enable
the user to write to and read data from the data EEPROM that
resides on the chip. The header file EE14.H must be included
if this library is to be used.
Read_EEProm()
  Function    Reads a byte from the data EEPROM
  Syntax      int Read_EEProm(registerw addr);
  Return      Byte read from the EEPROM
  value
  Remarks     addr is the address from which the byte is
              to be read. It is in the range 0x00 to
              0x3F
Write_EEProm()
  Function    Writes a byte to the data EEPROM
  Syntax      void Write_EEProm(registerx addr,
              registerw data);
  Return      None
  value
  Remarks     data is the byte to be written to the data
              EEPROM. addr is the address in which the
              byte is to be written. It is in the range
              0x00 to 0x3F.

Macros defined in EE14.H:

  Macro                 Action
  Enable_EE_WR_Int      Enables EEPROM write complete interrupt
  Enable_EE_WR          Enables writes to the data EEPROM
  Disable_EE_WR         Disables writing to the data EEPROM
  EEProm_Rd             Read value from EEPROM
  Global_Int_Disable    Global Interrupt Disable
  Global_Int_Enable     Global Interrupt Enable
  Clr_EE_Int            Clear EEPROM write interrupt flag
  EEProm_WR_Err         TRUE if writing to EEPROM has error
  Do_EE_Write           Initiate write to EEPROM
  EEProm_Writing        TRUE while EEPROM is still writing
  EEProm_WR_Int         TRUE when EEProm interrupt occurs


5.7  Using the 4 Channel A/D

The header file AD71.H must be included to use this library.
The library has two main functions and one macro. There are
simpler macros in the header file AD71.H. Please refer to
the example AD71.C on the distribution disk for the usage of
the functions.

INIT_A2D(RAConf, Clk)                                   (macro)
  Function    Configures I/O pins related to A/D
              operation and sets the clock for A/D
              conversion.
  Syntax      INIT_A2D(RAConf, Clk);
  Return      None
  value
  Remarks     RAConf can take one of the following
              values Where A designates analog input, D
              digital input, VREF the reference voltage,
              and VDD the supply voltage:

              Conf       RA0    RA1   RA2    RA3     VREF

              ANA4_VDD   A      A     A      A       VDD
              ANA3_VREF  A      A     A      VREF    RA3
              ANA2_VDD   A      A     D      D       VDD
              ANA0       D      D     D      D       VDD


              Clk can take the following values:

              Clk      Description
              FOsc_2   1/2 the clock frequency on the
                       OSC1 pin is used
              FOsc_8   1/8 the clock frequency on the
                       OSC1 pin is used
              FOsc_32  1/32 the clock frequency on the
                       OSC1 pin is used
              FRC      The internal RC oscillator is
                       used
Select_A2D_Ch();
  Function    Selects an A/D channel for conversion
  Syntax      void Select_A2D_Ch(registerx channel);
  Return      None
  value
  Remarks     channel can take one of the values Ch0,
              Ch1, Ch2 or Ch3
ConvertAD();
  Function    Begins conversion of the A/D module, loops
              until the conversion is done, and returns
              the value in ADRES
  Syntax      unsigned char Convert();
  Return      Result of A/D conversion from the register
  value       ADRES.

The following macros are defined in AD71.H:
  Macro                 Action
  Global_Int_Enable     Enables all unmasked interrupts
  Global_Int_Disable    Disables all interrupts
  Enable_A2D_Int        Unmasks A/D done conversion interrupt
  Clr_A2D_Int           Clears A/D interrupt flag
  Turn_A2D_On           Turns on A/D module
  Turn_A2D_Off          Turns off A/D module
  Begin_A2D_Conv        Starts A/D conversion
  Done_A2D_Conv         True when conversion is done
  A2D_Result            A/D conversion result
  A2D_Interrupt         A/D done conversion interrupt occurred


5.8  Using the 8-channel A/D

The PIC16C74 has an eight channel A/D converter. The header
file AD74.H must be included if this A/D library is to be
used. This file works for all PIC16C7x which have an 8 bit
A/D converter. See the example AD74.C.

INIT_A2D(RAConf, Clk)                           (macro)
  Function   Configures I/O pins for A/D operation and
             sets the clock for A/D conversion
  Syntax     INIT_A2D(RAConf, Clk);
  Return     None
  value
  Remarks    Clk can take one of the following values:

             Clk         Description

             FOsc_2      1/2 the clock frequency on the OSC1
                         pin is used
             FOsc_8      1/8 the clock frequency on the OSC1
                         pin is used
             FOsc_32     1/32 the clock frequency on the
                         OSC1 pin is used
             FRC         The internal RC oscillator is used

             Conf can take one of the following values
             where A designates analog input, D digital
             input, VREF the reference voltage, and VDD
             the supply voltage:

   Conf      RA0  RA1  RA2  RA5  RA3  RE0  RE1   RE2 VREF

   ANA8_VDD   A    A    A    A    A    A    A    A   VDD
   ANA7_VREF  A    A    A    A    VREF A    A    A   RA3
   ANA5_VDD   A    A    A    A    A    D    D    D   VDD
   ANA4_VREF  A    A    A    A    VREF D    D    D   RA3
   ANA3_VREF  A    A    D    D    A    D    D    D   VDD
   ANA2_VREF  A    A    D    D    VREF D    D    D   RA3
   ANA0       D    D    D    D    D    D    D    D   -

Select_A2D_Ch();
  Function    Selects an A/D channel for conversion
  Syntax      void Select_A2D_Ch(registerx channel);
  Return      None
  value
  Remarks     channel can take one of the values Ch0,
              Ch1, Ch2, or Ch3
ConvertAD();
  Function    Begins conversion of the A/D module, loops
              until the conversion is done, and returns
              the value in ADRES
  Syntax      unsigned char Convert();
  Return      Result of A/D conversion from the register
  value       ADRES


The following macros are defined in AD74.H:

  Macro                 Action
  Global_Int_Enable     Enables all unmasked interrupts
  Global_Int_Diabel     Disables all interrupts
  Enable_A2D_Int        Unmasks A/D done conversion interrupt
  Clr_A2D_Int           Clears A/D interrupt flag
  Turn_A2D_On           Turns on A/D module
  Turn_A2D_Off          Turns off A/D module
  Begin_A2D_Conv        Starts A/D conversion
  Done_A2D_Connv        True when conversion is done
  A2D_Result            A/D conversion result
  A2D_Interrupt         A/D done conversion interrupt occurred


5.9  PIC17CXX Library Reference

The following sections describe the library functions
available for the PIC17CXX.


5.9.1     Delay Library for 17CXX:

This library has delay functions for various clock
frequencies. The header file DELAY16.H must be included to
use these routines.
A typical delay function, for example Delay_Ms_25MHz(), has
the following characteristics:
Delay_Ms_25MHz()
  Function     Delays for a number of milliseconds on a
               25MHz clock
  Syntax       Delay_Ms_25MHz(registerw delay);
  Return       None
  value
  Remarks      delay is the duration of the delay in
               milliseconds

Delay functions are also included for:
1)   Millisecond delays with 20 MHz, 16 MHz, 8 MHz, 4 MHz,
     2MHz, and 1MHz clocks
2)   Microsecond delays with 25 MHz, 20 MHz, and 16MHz
     clocks
3)   10 microsecond delays on 8 MHz, 4 MHz, and 2 MHz clocks


5.9.2     17CXX Asynchronous Serial communications

The serial communications library for the 17Cxx consists of
four functions. The header file <SER16.H> must be included
in the program. If parity is to be used the user must insert
one of the following define statements before including
SER16.H: #define ODD_PARITY or #define EVEN_PARITY. The
example SER16.C on the distribution disk illustrates the use
of this library.
  Note:
  The library declares one variable Ser_Status if no
  parity is used. If odd or even parity are used two
  additional internal variables are declared.

Setup_Async_Mode()
  Function     Enables serial port, sets it in
               asynchronous mode and sets the baud rate
               generator.
  Syntax       void Setup_Async_Mode(registerw
               SPBRG_value);
  Return       None
  value
  Remarks      Setup_Async_Mode() will use 8 bit
               transmission if no parity is required. If
               parity is used the transmission mode is 9
               bit. SPBRG_value is the value required by
               the baud rate generator to generate the
               appropriate baud rate for communications.
               SPBRG_value for a certain baud rate Baud
               and clock frequency ClkFreq can be
               computed as:
                    SPBRG_value =
                    ((10*ClkFreq/(4*Baud))+5)/10-1
Transmit()
  Function     Transmits a character via the
               asynchronous serial port.
  Syntax       void Transmit(registerw SerOutData);
  Return       None
  value
  Remarks      SerOutData is the character to be
               transmitted via the asynchronous serial
               port.  The Sent flag is set indicating
               that the character has  been placed in
               the transmission buffer. If ODD_PARITY or
               EVEN_PARITY is defined, Transmit()
               generates a parity for the character to
               be sent and sends it as the 9th bit.
Receive()
  Function     Receives a character from the
               asynchronous serial port
  Syntax       char Receive(void);
  Return       Returns the received character
  value
  Remarks      The received flag indicates that
               character has been removed from the
               receive buffer. If ODD_PARITY or
               EVEN_PARITY is defined, Receive()
               generates parity for the received
               character and compares it with the
               received parity. If there is mismatch the
               Parity_Err flag is set.

Macros defined in SER16.H:
  Macro           Action
  Set_Async_Mode  Sets USART in asynchronous mode
  Set_8bit_Tx     Sets transmission mode to 8-bits
  Set_9bit_Tx     Sets transmission mode to 9 bits
  Enable_Tx       Enables transmission from USART
  Set_Serial_Pins Puts RA4, RA5 in serial comm. mode
  Set_RA4_RA5     Puts RA4, RA5 in general I/O mode
  Set_8bit_Rx     Sets reception mode to 8-bits
  Set_9bit_Rx     Sets reception mode to 9-bits
  Char_Rxd        TRUE when a character is received
  Char_Txd        TRUE when a character is transmitted
  Enable_Tx_Int   Enable transmission interrupt
  Enable_Rx_Int   Enable reception interrupt
  Disable_Rx_Int  Disable reception interrupt
  Disable_Tx_Int  Disable transmission interrupt


6.   BCLINK Linker
==================

This section introduces the Byte Craft linker, BCLINK.
BCLINK is a software development tool designed to increase
the convenience, flexibility, and efficiency of your Byte
Craft Limited MPC Code Development System. BCLINK allows for
the linking of object modules compiled with the MPC Code
Development System.
Use BCLINK to link prepared object modules together and
build an executable program. Object files containing
functions commonly used in projects can be created and
linked into individual projects by using BCLINK.


6.1  Linking Math Routines

The MPC C compiler contains math routines for
multiplication, division and modulus. The source code for
these functions is in  MPC12.LIB, MPC14.LIB, and MPC16.LIB.
Normally, you would #include <math.h> in the .LNK file to
use the math library.


6.1.1     Temporary variables

You do not need direct access to library temporary variables
because they are accessed directly by MPCxx.LIB. If math
functions are used both inside and outside an interrupt
service routine, it may be necessary to save and restore the
contents of the variables _q, _r, _s, _t, _u.  In such case
you will need to declare variables as extern in your module.
This is accomplished by including the following lines in the
module that will access the variables:
  #define LINKER
  #include <math.h>
The statement #define LINKER will cause the library
variables to be declared in your module as extern which
allows access to them and avoids a re-declaration error.


6.2  Linking Program Modules

The purpose of using a linker is to link different modules
together into a final program.
There are two different techniques for writing and linking
programs with separate modules:
   Method I: Link modules and include all functions in
   all modules in your program.
   Method II: Link modules but only include some
   functions in your program. This method is often used
   with library modules.


6.2.1     Method I: Linking Files

     1)   Split your program into modules with only one
       containing a main()function.
     2)   Functions called from one module but defined in another
       must be declared as external in the calling module. For
       example, the sample file TMR0.C on the distribution disk
       uses the function Set_TMRO() which is in the module
       TIMER14.C. Therefore, in TMR0.C, Set_TMRO() is declared as:
          extern void Set_TMRO(int TMRO_Opt, int
          Presc_Value);
       Variables declared in one module and used in another
       must be declared as external. For example, the
       sample file  TMR0.C contains the original
       declaration of the variable i. When the function
       TIMER14.C uses the variable i it must be declared as
       extern. For example: extern int i;
     3)   Create a linker command file for the project.
     4)   Create a batch file that builds the project.


6.2.2     Method II: Creating and linking libraries

This method treats program modules as libraries: only
functions that are called are actually compiled and linked.
     1)   Place library functions in separate files between the
       directives #pragma library and #pragma endlibrary. Refer to
       the files  DELAY14.LIB and AD14.LIB on the distribution disk
     2)   When calling any library function from a module you
       must include the header file for the library in that module.
       The header file contains prototypes for all the functions in
       a given library. For example, DELAY14.H contains prototypes
       for all functions in DELAY14.LIB. Do not declare library
       functions as extern.
     3)   Create a linker command file for the project.
     4)   Create a batch file that builds the project

  Note:

  Library files do not need to resolve variable and
  function references at compile time. Do not #include any
  processor header files in library files.
  Library header files that do not contain variable
  declarations can be included in the modules that use
  their library functions. If a library header file has
  variable declarations, then the header file must be
  included in the .LNK file only. To access variables,
  declare them as extern in that module.


6.3  Linker Command Files

  important  note:

  The compiler ignores #pragma directives when creating
  object files. #pragma directives used in linker files
  override #pragma directives in source files. Place these
  directives in a separate file and include the file using
  an #include directive.

  You must create linker command files to configure BCLINK for
  development requirements. Each command file contains options
  required for a given project build.
  To call BCLINK with a linker command file give the command:

          BCLINK linkfile option

  The linkfile must be a linker command file. By default
  BCLINK uses an .LNK extension for linker command files so
  only the base name of a file which ends in .LNK need be
  specified.

  The option can be either of the following values:
     +b   Batch Mode which generates _ _LINK.BAT. The file
          _ _LINK.BAT provides information which is useful
          in debugging problems with linking. The file
          contains each instruction run during the process
          of compiling and linking the project.
      b   Calls the assembler or compiler.  This is the default.


6.3.1     Linker command file requirements

.    Compiler to use
.    Header files to include
.    Type of hex dump file
.    Object files to link together
.    Order to link object files together
.    Name of resulting hex dump file
.    Name of resulting map file (if one is created)
.    Name of the list file (if one is created)
.    Compiler options to use (if options are necessary)

  Note:

  If you are using Method I you must also #include the
  processor header files required both in each module and
  in the .LNK file.


6.3.2     Linker command file options

      .    C or C++ style comments. Comments are restricted to a
        single line in length.
      .    Blank lines. Blank lines are ignored and are useful for
readability.
      .    C preprocessor directives. All C preprocessor
        directives are allowed.


6.4  Linker Commands

The following commands are allowed in BCLINK  command files:

  COMMAND      COMMAND={ directives }

          COMMAND passes directives to the compiler or
          assembler. Directives are used to determine the
          format of the hex file and can be used to define
          variables and select compiler options.
          The following directives are allowed:
          ?    Display a message listing all command options
          currently available.
          +da  Generate an ASCII format hex dump file
          option.
          +di  Generate a 16 bit Intel format hex dump file.
               Specify an alternative Intel format file by
               using one of the following options:
               +dINHX8M  Merged 8 bit
               +dINHX8S  Split 8 bit
               +dINHX32  Extended 32 bit
          +ds  Generate a standard 16 bit Motorola S format
          hex  dump.
               Specify an alternative Motorola format file
               by using one of the following options:
               +dS2 24 bit
               +dS3      32 bit
          +e   Generate an error file. If no errors are
          found an empty error file is generated.
          -e   Do not generate an error file. This is the
          default.
          +i   Switch to 16 bit int and short data types.
          -i   Switch to 8 bit  int and short data types.
          This      is the default.
          +l   Generate a list file.
          -l   Do not generate a list file. This is the
          default.
          +o   Generate an object file.
          -o   Do not generate an object file. This is the
          default.
          +x   Generate the cross reference file.
          -x   Do not generate a cross reference file. This
               is the default.
          c=codename
               Generate a code file named codename.
             d identifier[=constant]
               Define identifier before compiling source
               file. This option is equivalent to a #define
               directive. A constant value may be assigned
               to the defined identifier. More than one -
               d option may be used on the same command
               line.
          d=hexname
               Generate a HEX code file named hexname.
          e=errname
               Generate an error file named errname.
          l=listname
               Generate a list file named listname.
          o=objectname
               Generate an object file named objectname.
          x=xrefname
               Generate a cross reference file named
          xrefname.
          v=video
               Change the video mode used by the compiler.
          video can be specified as MONO, CGA,    EGA, or
          VGA.
  COMPILER     COMPILER=compiler or ASSEMBLER=assembler
          The COMPILER and ASSEMBLER command tells BCLINK
          which compiler or assembler to use for final code
          generation. This statement must be included in a
          linker command file.
  ERROR        ERROR=filename
          The ERROR linker command tells BCLINK to produce
          an error file called filename.ERR.
          The error file format is identical to the error
          file generated by the compiler. Each line of the
          error file has the name of the source file in
          which the error occurred, the line number, and an
          appropriate error message.
  HEX          HEX=filename
          The HEX linker command tells BCLINK to produce a
          hex dump file called filename.HEX in one of three
          formats. If a filename is not specified BCLINK
          uses linkfile.HEX.
          The format of the resulting hex dump is set using
          COMMAND={directives}.
  LIBRARY      LIBRARY=filename [, filename...]or
               LIB=filename [, filename...]
          The LIBRARY linker command tells BCLINK which
          library file contains functions not defined in the
          object files. More than one object file may be
          specified using the same command by separating the
          file names with commas. Library functions that are
          not used in object code are not linked into that
          code.
  LIST         LISTING=filename or LIST=filename
          The LISTING command instructs BCLINK to produce a
          list file called filename.LST. Without this
          command BCLINK produces no list file.
  MAP          MAP=filename
          The MAP linker command tells BCLINK to produce a
          map file called filename.MAP. This file contains a
          list of modules, local symbols and global symbols
          used in the program listed in the order they
          appear in the source file. Without this command
          BCLINK produces no map file.
  OBJECT       OBJECT=filename[, filename...] or
               OBJ=filename [, filename...]
          The OBJECT linker command tells BCLINK which
          object files to link together. Separate OBJECT
          commands can be used for each object file or all
          object files can be listed separated by commas
          after the OBJECT command.
  OPTION       OPTION=option
          Set a #pragma option compiler directive. The
          option specified uses the same letter as used by
          the #pragma option directive
  #pragma option directive       OPTION argument
  #pragma option v              OPTION=v
  #pragma option s1             OPTION=s1


6.5  Sample Linker Command File

A simple linker command file can be used to link the sample
files on the distribution disk:
  compiler=MPC.EXE
  #include <16C71.H>
  COMMAND=+dINHX8M
  ERROR=AD
  HEX=AD
  LISTING=AD
  OPTION=v
  OBJECT=AD71,DELAY14,AD14

  Note:
  The processor header files need not be included in the
  library files DELAY14.LIB and AD14.LIB. It is necessary
  to include the header file in both AD.LNK and AD71.C.

  /* Compiler name */
  compiler = MPC.EXE
  
  /* Header files */
  #include <16c621.h>
  
  COMMAND  = +dINHX8M
  ERROR    = TIMER
  HEX      = TIMER
  LISTING  = TIMER
  OPTION   = v
  OBJECT   = TMR0,TIMER14

  Important  note:
  The order in which object files are specified determines
  their positions in program memory.


6.6  Linker Batch File

Once the linker command file in created the final step is
the project build. You can use a make utility to compile and
link files. A DOS batch file is used in the following example.
It calls MPC to compile the source modules which are then linked
using BCLINK:

  MPC AD71.C +o
  MPC DELAY14.LIB +o
  MPC AD14.LIB +o
  BCLINK AD.LNK +l +e

In the example above the MPC compiler is first called to
compile each source module to an object file using the +o
option. BCLINK is then called with the appropriate linker
command file, AD.LNK, and the necessary options. The option
+l generates a listing file and the +e option generates an
error file.

  Note:

  Any options specified in the .LNK file override options
  given on the command line which executes the .LNK file.

The following example runs the TIMER.LNK example.

  MPC tmr0.C +o
  MPC timer14.C +o
  BCLINK timer.lnk

6.7  Sample Project Link

This example is composed of the files TEST1A.C, TEST1B.C,
DELAY14.LIB, TEST1.LNK, and TEST1.BAT.

The variable b is declared in TEST1B.C and referenced in
TEST1A.C by declaring it as extern. Variable a is declared
in TEST1A.C and referenced in TEST1B.C in the same manner.
The function ClearWdt() is defined in TEST1A.C and called in
TEST1B.C by declaring it using a prototype as extern.
Similarly, getsum() is defined in TEST1B.C and called in
TEST1A.C

The variable bogus is declared as static in both TEST1A.C
and TEST1B.C. The two instances of bogus are treated as 2
independent variables: they do not share the same memory
location.

The header file <delay.h> is included in TEST1A.C so the
delay library function Delay_Ms_16MHz() can be used.
The header file <math.h> is included in TEST1.LNK so that
both TEST1A.C and TEST1B.C can perform math operations that
are done by the MPCxx.LIB.

In TEST1A.C <math.h> is included ONLY so that the module can
have access to the math library scratch variable _q. This is
useful when you need to save and restore these variables
during interrupts. Before <math.h> is #included, we #define
LINKER. This ensures that the temporary variables are only
re-declared as extern to avoid duplicate declaration errors.


6.8  Map File Format

The MAP linker command tells BCLINK to produce a map file
containing a list of all modules, local symbols, and global
symbols used in the program listed in the order they appear
in the source file.

A module entry starts with the word Module followed by the
source file name, the function name, the function start and
end addresses, and the function length in bytes. The
following is a sample of this format:
  Module C:\AD71.OBJ       main  0050 0075 0026
There is an entry for each block containing local symbols.
The entry starts with Local Symbols and the start and end
addresses of the block followed by separate entries for each
local symbol with its addresses. The Local Symbols entry
always precedes the Module entry for the function that
contains the local symbols.

  Local Symbols  0092 009D
    channel                           0000
  Module C:\AD71.OBJ         main  0050 0075 0026
  Module C:\DELAY14.OBJ      Delay_Us_16MHz  0076 0081  000C

Global Symbols are listed at the end of the .MAP file. The
format of this list is identical to the symbol table at the
end of the list file.


6.9  Linker Errors

Compiler name not defined
     The linker command file must contain a
     COMPILER=compiler directive.
Could not run compiler
     The linker could not find the compiler specified to
     generate the final code.
Name not the same as previously declared
     Two different names are specified for an ERROR, HEX or
     MAP output file.
Open comment without close
     An end of comment symbol was not found on the same line
     as the associated start of comment symbol. The linker
     command file can contain C or C++ style comments but
     they are limited to a single line in length.
Unable to open filename for input
     The linker could not open the object or library file
     filename.
filename not a LNK or OBJ file
     The linker command file or object file filename did not
     contain recognizable information.

7. LIMITATIONS
==============
 7.1 RAM pointers on 16 bit cores

   MPC V1.31 supports 8 bit pointers to access RAM variables and 16
   bit pointers to access ROM variables. In some of the Microchip
   processors there is more than 256 bytes of RAM area. This verrsion
   of the MPC compiler cannot use pointers to access RAM memory
   located above 255.

   MPC can access arrays in this area and can allocate variables in this
   area.
