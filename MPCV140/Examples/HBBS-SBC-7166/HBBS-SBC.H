/*  HBBS-SBC.H
    
    This program was written by Roger P. Ries ---- February 3, 2009
    
    Copyright 2009 --- Ries Labs, Inc. --- All rights reserved.
*/

enum BOOL
{
	FALSE,
	TRUE
};

/* commands which can be received from the HBBS host computer */
#define ENQUIRY       '1'  /* HBBS host command -- request for a rotor position report */
#define SEND_SIGNON   '2'  /* send the signon message */
/* note that neither of the re-start commands will reset the quadrature counter */
#define COLD_START    '0'  /* HBBS host command -- perform a cold re-start using the COPS system */
#define WARM_START    '3'  /* HBBS host command -- perform a warm re-start */
#define REPORT_RESET  '4'  /* HBBS host command -- report if a reset has occurred */
#define IDENTIFY_VER  '8'  /* HBBS host command -- identify the firmware version */
#define IDENTIFY_DEV  '9'  /* HBBS host command -- identify device command - respond with "my identity" */
#define MY_IDENTITY   '1'  /* identity character for the HBBS angle sensor */
#define MY_VERSION    '1'  /* short indentification for the firmware version */

/* CONFIGURATION SETTINGS */
/* define which controls whether the HIGH or LOW range of baud rates is used */
#define BR_HIGH        0  /* set to 1 for "high" baud async baud rates, 0 for "low" baud rates */
/* define which controls whether or not the watchdog timer hardware will be used */
#define USE_WDT     TRUE  /* set to TRUE to used the hardware watchdog timer circuit, FALSE to not use it */
/* defines for the MCU configuration */
/* set the configuration bits (are in EPROM, above the normal 8K words) at 0x2007 */
/* defines that are not in the ByteCraft header file */
/* FOSC1   FOSC0
]  1       1       RC Oscillator
   1       0       HS (high speed) crystal oscillator (also compatible with external osc)
   0       1       XT crystal or ceramic resonator (lower speed - up to ~ 4 MHz)
   0       0       LP low power (up to ~ 200 KHz ) crystal or ceramic resonator */ 
#define FOSC0            1  /* oscillator type config bits */
#define FOSC1            2
#define WDTE             4  /* watchdog timer enable bit */
#define PWRTEL           8  /* power up timer enable bit (active low) */
/* both sets of code protection bits must be set to the same
   values before the code protection scheme is enabled.
   CP1  CP0
   1    1    program memory code protection is turned "off"
   1    0    0x800 to 0xFFF is code protected
   0    1    0x400 to 0xFFF is code protected
   0    0    0x000 to 0xFFF (entire code memory) is code protected  */
#define CP00            16  /* code protection bits (1st copy) */
#define CP01            32
#define BODEN           64  /* brown out reset enable */
#define LVP            128  /* Low Voltage In Circuit Programming Enable Bit */
#define CPD            256  /* Data EE Memory Code Protection Disable bit (1 disables EEPROM code protection) */
#define WRT0           512  /* un-protected program (Flash) memory write enable (flash writable under EECON control) */
#define UNIMP         1024  /* not implemented (reads 1) in PIC16F87X devices (the X means 3, 4, 6, or 7) */
#define WRT1          1024  /* implemented in PIC16F87XA devices (the X means 3, 4, 6, or 7) -- i.e. "A" devices */
#define DEBUG         2048  /* Debug feature disable (1 disables In circuit debugger) and allows RB6 and RB7 to be I/O */
#define CP10          4096  /* code protection bits (must be set or reset same as CP00) */
#define CP11          8192  /* code protection bits (must be set or reset same as CP01) */
#define CP_OFF      0x3030  /* all code protection is disabled */
#define CP_ON       0x0000  /* code protection is enabled for entire FLASH EPROM */
#define DP_OFF         CPD  /* data memory protection is turned OFF */
#define DP_ON            0  /* data memory protection is turned ON */
/* CP_OFF ===> code protection bits OFF (ones) (code protection disabled) */
/* watchdog timer is enabled or disabled as set above */
/* FOSC1,FOSC0 = 10 to select the high speed crystal oscillator option */
/* PWRTEL = 0 to enable the power up reset timer */
/* BODEN = 1 --- enable brown out detection reset */
/* LVP = 0 --- disables low voltage in-circuit serial programming */
/* WRT = 0 --- disables writing to the FLASH memory under EECON control */
/* CPD = 1 --- data EEPROM is protection is turned OFF */
/* DEBUG = 1 --- disables in circuit debugger and allows RB6 and RB7 to be used for I/O */
#if ( USE_WDT == TRUE )
#pragma __CONFIG @ 0x2007 = CP_ON | DP_ON | BODEN | DEBUG | WDTE | FOSC1;
#else
#pragma __CONFIG @ 0x2007 = CP_ON | DP_ON | BODEN | DEBUG | FOSC1;
#endif

struct b2    /* definition of two byte stucture variable */
{
    int lo;
    int hi;
};

union ul2b  /* definition of variable - both unsigned long and two bytes */
{
    unsigned long ul; /* 16 bit unsigned long (word) accessibility */
    struct b2 b;      /* two bytes accessibility  */
};

/* note: it is a good idea to define this structure in the order
   llb, lmb, hmb since this is the storage order used by the
   PIC MCUs -- so values stored using this structure will be in the
   same order as long values stored by the MCU. This mainly avoids
   confusion.  There is no 24 bit variable which could be combined
   with this structure in a union that would mandate the given order. */
struct b3
{
	unsigned int llb;
	unsigned int lmb;
	unsigned int hmb;
};

/* note: it is a good idea to define this structure in the order
   llb, lmb, hmb, hhb since this is the storage order used by the
   PIC MCUs -- so values stored using this structure will be in the
   same order as long values stored by the MCU. This mainly avoids
   confusion.  There is no 32 bit variable which could be combined
   with this structure in a union that would mandate the given order. */
struct b4
{
	unsigned int llb;
	unsigned int lmb;
	unsigned int hmb;
	unsigned int hhb;
};

/* Some Common ASCII characters */
#define ASCCR            13  /* ASCII carraige return */
#define ASCLF            10  /* ASCII line feed */
#define ASCBL            32  /* ASCII blank (space) character */

/* #define the baud rate & timing constants according to the crystal frequency */
#define XOSCFREQ    3  /* set this define to match the oscillator crystal frequency (3 for 19.6608 MHz) */
/* note: bit #2 of TXSTA must be set if BR_HIGH is defined as 1 (true) and this is currently not done in this
   firmware.  bit #2 must be cleared if BR_HIGH is defined as 0 (false) -- this is how the firmware
   currently sets TXSTA -- but currently is not dependent on the define BR_HIGH.  This means that currently
   all the baud rate values used must be "low" speed ones. */
/* defines for SPBRG if the crystal frequency is 9.8304 MHz:
X	HIGH	LOW
0	614400	153600
1	307200	76800
2	204800	51200
3	153600	38400
4	122880	30720
5	102400	25600
6	87771	21943
7	76800	19200
15	38400	9600
31	19200	4800
63	9600	2400
127	4800	1200
255	2400	600
*/
#if XOSCFREQ == 0
#if BR_HIGH == 1
#define BR614400        0
#define BR307200        1
#define BR204800        2
#define BR153600        3
#define BR122880        4
#define BR102400        5
#else
/* note: the following defines require the LOW speed option setting
   i.e. BRGH bit (bit #2, value = 4) in TXSTA is LOW */
#define BR153600        0    /* 153600 bps */
#define BR76800         1    /* 76800 bps */
#define BR51200         2    /* 51200 bps */
#define BR38400         3    /* 38400 bps */
#define BR19200         7    /* 19200 bps */
#define  BR9600        15    /* 9600 bps  */
#define  BR4800        31    /* 4800 bps  */
#define T2SECS         75    /* timer #1 overflow every 26.66667 milliseconds, so 75 overflows = 2.000 seconds */
#endif
#endif

#if XOSCFREQ == 1
/* defines for SPBRG if the crystal frequency is 12.288 MHz */
/* note: the following defines require the HIGH speed option setting
   i.e. BRGH bit (bit #2, value = 4) in TXSTA is HIGH */
#if BR_HIGH == 1
#define BR768000        0    /* 768000 bps */
#define BR384000        1    /* 384000 bps */
#define BR256000        2
#define BR192000        3
#define BR153600        4
#define BR128000        5
#define BR109714        6
/* note: the following defines require the LOW speed option setting
   i.e. BRGH bit (bit #2, value = 4) in TXSTA is LOW */
#define BR192000        0    /* 192000 bps */
#define BR96000         1    /* 96000 bps */
#define BR64000         2    /* 64000 bps */
#define BR48000         3    /* 48000 bps */
#define BR38400         4    /* 38400 bps */
#define BR19200         9    /* 19200 bps */
#define  BR9600        19    /* 9600 bps  */
#define  BR4800        39    /* 4800 bps  */
#endif
#endif

#if XOSCFREQ == 2
/* defines for SPBRG if the crystal frequency is 14.7456 MHz
X	HIGH	LOW
0	921600	230400
1	460800	115200
2	307200	76800
3	230400	57600
4	184320	46080
5	153600	38400
6	131657	32914
7	115200	28800
8	102400	25600
9	92160	23040
10	83782	20945
11	76800	19200
23	38400	9600
47	19200	4800
95	9600	2400
191	4800	1200
*/
/* note: these following defines require the HIGH speed option settting
   i.e. BRGH bit (bit #2, value = 4) in TXSTA is HIGH */
#if BR_HIGH == 1
#define  BR921600        0    /* 921600 bps */
#define  BR460800        1    /* 460800 bps */
#else
/* note: the following defines require the LOW speed option setting
   i.e. BRGH bit (bit #2, value = 4) in TXSTA is LOW */
#define  BR230400        0    /* 230400 bps */
#define  BR115200        1    /* 115200 bps */
#define  BR76800         2    /* 76800 bps */
#define  BR57600         3    /* 57600 bps */
#define  BR38400         5    /* 38400 bps */
#define  BR19200        11    /* 19200 bps */
#define  BR9600         23    /* 9600 bps  */
#define  BR4800         47    /* 4800 bps  */
#endif
#endif

#if XOSCFREQ == 3
/* defines for SPBRG if the crystal frequency is 19.6608 MHz:
X	HIGH	LOW
0	1228800	307200
1	614400	153600
2	409600	102400
3	307200	76800
4	245760	61440
5	204800	51200
6	175543	43886
7	153600	38400
8	136533	34133
9	122880	30720
10	111709	27927
11	102400	25600
12	94523	23631
13	87771	21943
14	81920	20480
15	76800	19200

31	38400	9600
63	19200	4800
127	9600	2400
255	4800	1200
*/
/* note: the following defines require the HIGH speed option setting
   i.e. BRGH bit (bit #2, value = 4) in TXSTA is HIGH */
#if BR_HIGH == 1
#define  BR1228800       0    /* 1,228,800 bps */
#define  BR614400        1    /* 614400 bps */
#define  BR409600        2    /* 409600 bps */
#define  BR307200        3    /* 307200 bps */
#define  BR245760        4    /* 245760 bps */
#define  BR204800        5    /* 204800 bps */
#define  BR175543        6    /* 175543 bps */
#define  BR153600        7    /* 153600 bps */
#define  BR122880        9    /* 122880 bps */
#define  BR76800        15    /*  76800 bps */
#define  BR38400        31    /*  38400 bps */
#else
/* note: the following defines require the LOW speed option setting
   i.e. BRGH bit (bit #2, value = 4) in TXSTA is LOW */
#define  BR307200        0    /* 307200 bps */
#define  BR153600        1    /* 153600 bps */
#define  BR76800         3    /* 76800 bps */
#define  BR38400         7    /* 38400 bps */
#define  BR19200        15    /* 19200 bps */
#define  BR9600         31    /* 9600 bps  */
#define  BR4800         63    /* 4800 bps  */
#endif
#define T1SEC          75    /* timer #1 overflows every 13.3333333 milliseconds, so 75 overflows = 1.000 seconds */
#define T2SECS        150    /* timer #1 overflows every 13.3333333 milliseconds, so 150 overflows = 2.000 seconds */
#endif

/* the PIC16F876 PORT A has 6 bits */
#define SPRA0           0  /* spare bit (output) */
#define SPRA1           1  /* spare bit (output) */
#define SPRA2           2  /* spare bit (output) */
#define SPRA3           3  /* spare bit (output) */
#define SPRA4           4  /* spare bit (output) */
#define SPRA5           5  /* spare bit (output) */
#define TRISA_VAL    0x00  /* all bits outputs */
#define PORTA_IV     0x00  /* initial value is all outputs low */

/* defines for PORTB */
#define RB0             0
#define RB1             1
#define RB2             2
#define RB3             3
#define RB4             4
#define RB5             5
#define RB6             6
#define RB7             7
#define TRISB_IV     0x00  /* all PORTB bit are (initially) outputs */
#define PORTB_IV     0x00  /* all bits are set for low output */
#define ALL_OUTPUT   0x00  /* all bits are outputs */ 
#define ALL_INPUT    0xFF  /* all bits are inputs */

/* defines for PORTC */
/* bits 4 and 5 are currently spares and programmed as outputs set to zero */
#define SEL1            0  /* quadrature counter SEL1 address selector (output) */
#define SEL2            1  /* quadrature counter SEL2 address selector (output) */
                           /* CCP1 (smart eye sync pulse causes CCP1 interrupt) (input) */
#define ENBLN           3  /* quadrature counter output enable (active low) (output) */
#define SPRC4           4  /* spare bit (output) */
#define SPRC5           5  /* spare bit (output) */
#define TXD             6  /* ASYNC TRANSMIT DATA output -- set as an output */
#define RXD             7  /* ASYNC RECEIVE DATA input -- set as an input */

/* Output pin defines */
//note: Data bus is on port B
#define NWR PORTC.0			//Write (active low)
#define NCS PORTC.1			//Chip select (active low)
//#define NLCTR_NLLTC LATDbits.LATD2	//External load command (active low)
//#define NABGT_NRCTR LATDbits.LATD1	//External cntr reset or a/b enable gate (active low)
//#define NCY	LATCbits.LATC1			//input
//#define NBW LATCbits.LATC2			//input
#define C_ND PORTC.3			//control or data register
#define NRD PORTC.4			//Read (active low)


#define OUT 0
#define IN 1

//Fcn definitions
void comm_dir(int dir);
void bus_out(unsigned char byte);
unsigned char bus_in();
void write_ctrl(unsigned char reg, unsigned char byte);
void write_PR(unsigned int value);
unsigned int read_reg(unsigned char reg);
void delay();
void latchWR();
unsigned char latchRD();

//Control registers
#define MCR 0
#define ICR 1
#define OCCR 2
#define QR 3
//Readable registers
#define OL 0
#define OSR 1



#define TRISC_VAL    0x84  /* bits 0, 1, 3, 4, 5, 6 are outputs, 2 and 7 are inputs */
#define PORTC_IV     0x48  /* bits 0, 1, 2, 4, 5, 7 are zero, 3 and 6 are 1 */

/* watchdog timer information:

   WDT time-out times:
   
   PS2 PS1 PS0   time out interval
     0   0   0   18 to 33 milliseconds
     0   0   1   36 to 66 milliseconds
     0   1   0   72 to 132 milliseconds
     0   1   1   144 to 264 milliseconds
     1   0   0   288 to 528 milliseconds
     1   0   1   576 to 1056 milliseconds
     1   1   0   1.152 to 2.112 seconds
     1   1   1   2.304 to 4.224 seconds
*/