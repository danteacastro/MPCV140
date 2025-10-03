/********************************************************
 *  Device driver for 4 bit LCD interface using         *
 *  Hitachi H2570 controllers. These displays are in    *
 *  configurations from one line by 16 characters to    *
 *  4 lines by 40 characters                            *
 *                                                      *
 *  This routines may be adapted for any purpose when   *
 *  used with the Byte Craft Limited Code Development   *
 *  systems.  No warranty is implied or given as to     *
 *  their usability for any purpose.                    *
 *                                                      *
 *       (c) Copyright 1990                             *
 *       Byte Craft Limited                             *
 *       Waterloo, Ontario                              *
 *       Canada N2J 4E4                                 *
 *       (519) 888-6911                                 *
 *                                                      *
 *       Walter Banks                                   *
 ********************************************************/


registerx index;
#pragma option p ;

/*
ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
               ³
               ³
               ³
          Pn0  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
          Pn1  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÅ¿
          Pn2  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÅÅ¿
          Pn3  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÅÅÅ¿
  E Clock Pn4  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿      ³³³³
 Register Pn5  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄ¿    ³³³³
 Select   Pn6  ÃÄ                  ³ ³    ³³³³
          Pn7  ÃÄ                  ³ ³    ³³³³
               ³                   ³ ³    ³³³³
               ³                   ³ ³    ³³³³
               ³                   ³ ³    ³³³³
               ³          Vcc      ³ ³    ³³³³
ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ           Â       ³ ³    ³³³³
                           ÀÂÄÄÄÄ¿ ³ ³    ³³³³
                            ³    ³ ³ ³    ³³³³
                           ÚÁ¿   ³ ³ ³    ³³³³
                       20K ³ ÃÄÄÄÅ¿³ ³    ³³³³
                       pot ÀÂÙ   ³³³ ³    ³³³³
                      ÚÄÄÄÄÄÁÄÄÄÂÅÅÅ¿³    ³³³³
                      ³       1 ³³³³³³³³³³³³³³ 14
                      ³       ÚÄÁÁÁÁÁÁÁÁÁÁÁÁÁÁÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
                     ÄÁÄ      ³ øøøøøøøøøøøøøø             ³
                      Ä       ³  Liquid Crystal Display    ³
                              ³                            ³
                              ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ
*/


#define LCDdata PORTD     /*  Data output         */
#define LCD_RS PORTD.5    /*  Register select bit */
#define LCD_E  PORTD.4    /*  Clock bit           */

/********************************************************
 * wLCDdat - Write data word to LCD peripheral          *
 *	Enter with data word in accumulator             *
 *	Delay ÷120æS after data write                   *
 ********************************************************/

void wLCDdat(unsigned int tempa)
  {
       LCDdata = tempa >> 4;   /* Write HI nybble word to LCD */
       LCD_RS  = 1 ;           /* RS->1 */
       LCD_E   = 1 ;           /* E->1  */
       LCD_E   = 0 ;           /* E->0  */
       LCD_RS  = 0 ;           /* RS->0 */
       LCDdata = tempa & 0x0f; /* Write LO nybble word to LCD */
       LCD_RS  = 1 ;           /* RS->1 */
       LCD_E   = 1 ;           /* E->1  */
       LCD_E   = 0 ;           /* E->0  */
       LCD_RS  = 0 ;           /* RS->0 */

       index = 20;
       while (--index);        /* 120usec $$$$*/
  }

/*********************************************************
 * wLCDctrl4 - Write control word to LCD peripheral      *
 *      configured as a 4 bit interface                  *
 *	Enter with control word in accumulator           *
 *	Delay ÷4.5mS if A=0x01 or 0x02 else delay ÷120æS *
 *********************************************************/
void wLCDctrl4(unsigned int tempa)
  {

       LCDdata = tempa >> 4;   /* Write HI nybble to LCD */
       LCD_E   = 1 ;           /* E->1  */
       LCD_E   = 0 ;           /* E->0  */
       LCDdata = tempa & 0x0f; /* Write LO nybble to LCD */
       LCD_E   = 1 ;           /* E->1  */
       LCD_E   = 0 ;           /* E->0  */
       index = 20;
       while (--index);        /* 120usec   */
       if (tempa <= 2)
        {
         while (--index);   /* 4.6 ms or so delay */
         while (--index);
         while (--index);
        }
  }

void initLCD(void)
  {
    /* LCD display peripheral initialization */
    wLCDctrl4(0x24); /*  Function Set- 4-bit,1-line,5X7 */
    wLCDctrl4(0x0c); /*  Display on, Cursor off         */
    wLCDctrl4(0x06); /*  entry mode- Inc addr, no shift */
    wLCDctrl4(0x01); /*  Clear Display */
  }

void putcharLCD(char sci_char)
  /* Send a character to the LCD display */
   {
    if ((sci_char == 0x0a) || (sci_char == 0x0d))   /* Look for a LF */
       wLCDctrl4(0x01); /*  Clear Display */
    else
       wLCDdat(sci_char);
   }

/*
void cputsLCD(char *__putstr)
  {
    char __ps;
    while(__ps = *__putstr++)
        putcharLCD(__ps);
  }
*/

/* Many embedded microcomputers handle arrays better than pointers */

#define cputsLCD(s)		\
   {				\
   char i=0; 			\
   while(1)			\
      {				\
      ch = s[i++]; 		\
      if(ch==0)			\
      break;			\
      putcharLCD(ch);		\
      }				\
   }

