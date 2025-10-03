#pragma option v;
/*
   These routines may be adapted for any purpose when
   used with the MPC Code Development system.  No
   warranty is implied or given as to their usability
   for any purpose.

        (c) Copyright 1995-96

        Byte Craft Limited
        Waterloo, Ontario
        Canada N2J 4E4
        (519) 888-6911

        Sherif Abdel-Kader

  This program contains functions for sending numbers and strings over
  the serial port.
*/

#include <16C74.h>


#include <math.H>

#define Set_Async_Mode  TXSTA.SYNC = 0
#define Set_8bit_Tx     TXSTA.TX9  = 0
#define Enable_Tx       TXSTA.TXEN = 1
#define Set_Serial_Pins RCSTA.SPEN = 1
#define Set_8bit_Rx     RCSTA.RX9  = 0
#define Enable_Rx       RCSTA.CREN = 1
#define CHAR_RXD        PIR1.RCIF
#define CHAR_TXD        PIR1.TXIF


#define BAUD2400_4MHZ   25

/* Serial port functions */
void Setup_Serial(registerw SPBRG_value);
char getchar(void);
void putchar(registerw Byte);

/* Standard I/O functions */
void puts(char far *s);
unsigned char bin2hex(unsigned char x);
void write_hex(unsigned long x);
void write_dec(unsigned long x);

//-----------------------------------------------------------------------

void main()
{
 char ch;

 int y = 0x3B;
 long l = 0x1234;

 Setup_Serial(BAUD2400_4MHZ); // (2400 baud @ 4MHz input clock)
 puts("Hi there, how are you ?\r\n");
 puts("This is a smiling face : ");
 putchar('');
 puts("\r\n ...and l = ");
 write_hex(l);
 puts("\r\nA decimal number: ");
 write_dec(1234);
 puts("\r\n variable (y) in decimal = ");
 write_dec(y);
 puts("\r\nFrom this point on I echo back whatever I receive from the UART!\r\n");

 while(1)
  {
   ch = getchar();
   putchar(ch);
  }

}

#pragma option +l;
//-----------------------------------------------------------------------
void Setup_Serial(registerw SPBRG_value)
{
  SPBRG = SPBRG_value;
  Set_Async_Mode;
  Enable_Tx;
  Set_8bit_Tx;
  Enable_Rx;
  Set_8bit_Rx;
  Set_Serial_Pins;
}
//-----------------------------------------------------------------------
void putchar(registerw Byte)
{
 while(!CHAR_TXD);
 TXREG = Byte;
 PIR1.TXIF=0;
}
//-----------------------------------------------------------------------
char getchar(void)
{
 while (!CHAR_RXD);
 return(RCREG);
}
//-----------------------------------------------------------------------
void puts(char far *s)
{
 while (*s)
   {
    putchar(*s);
    s++;
   }
}
//-----------------------------------------------------------------------
unsigned char bin2hex(unsigned char x)
{
 if ((x>=0) && (x<=9)) // '0'..'9'
   return x+'0';      //  Just add ASCII of '0'
 else
   return x+'0'+7;      // Hex digit, add extra 7
}
//-----------------------------------------------------------------------
void write_hex(unsigned long x)
{
 if (x>0xFF)  // 16-bit number
   {
    putchar(bin2hex( x >>12 ));
    putchar(bin2hex((x >> 8) & 0x0F));	
   }
 putchar(bin2hex((x >> 4) & 0x0F));  // Print hi byte
 putchar(bin2hex(x & 0x000F));  // Print low byte
}
//-----------------------------------------------------------------------
void write_dec(unsigned long x)
{
 if (x>99)
   {	
    putchar(bin2hex(x / 1000));
    x = x % 1000;
    putchar(bin2hex(x / 100));
    x = x % 100;
   }	    
 putchar(bin2hex(x / 10));
 x = x % 10;
 putchar(bin2hex((char)x));
}
//-----------------------------------------------------------------------



