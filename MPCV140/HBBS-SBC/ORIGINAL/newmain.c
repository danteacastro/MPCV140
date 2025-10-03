/*	HBBS-SBC.C  ---- Program for the HBBS Single Board Computer to be
    used with the HBBS balancer system -- to provide data for angle indication
    for the part being balanced.
    
    The MCU of this system is normally in an idle state -- waiting for a command
    from the host computer.  When the command is received, it processes the command.
    
    Normally, the command is to process the signals from the rotary quadrature encoder
    that is coupled to the part being balanced, so that the encoder rotates (more or
    less) in synchronism with the part being balanced.  The encoder is coupled to the
    part using a belt drive and does not usually rotate in a 1:1 ratio with the part.
    There is also some chance of "slippage" between the part and the encoder so some
    precautions must be taken to prevent small amounts of slippage from causing large
    errors.
    
    The purpose of this unit is to provide the data for an angle indication (the angular
    position of the part being balanced) on the CRT display of the host computer.
    
    A pulse produced by the "Smart Eye" sensor on the balance system provides a "rotor
    sync" signal which is the basis for the angular position measurements.  This sensor
    is focused on a marking that is on the part being balanced.  When this marking passes
    in front of the sensor, the sync pulse is produced.  The significant feature of this
    sync pulse is either the rising or falling edge of the pulse.  The pulse occurs exactly
    once per rotation of the part being balanced -- the edge of the pulse defining the
    actual "zero degree" position of the part.
    
    The sync pulse is used to collect the current count in the quadrature encoder counter.
    The value collected corresponds to the encoder count associated with the end of one
    rotation of the part -- which is also the count associated with the beginning of the
    next rotation of the part.  The difference in the counts between two consecutive
    sync pulses is the number of encoder counts per revolution (360 degrees).
    
    This unit prepares a report and sends it to the host computer.  There are two type of reports
    which may be sent.  These are the "data" report and the "sync" report. Each type of report
    begins with its unique initial ("ID") character and is followed by the rest of the report.
    
    The "data" report will consist of its initial character, then 8 hex characters which are
    the "encoder count" -- which is the current value contained in the 32 bit quadrature encoder
    counter, then two "end" characters (ASCCR and ASCLF).
    
    The "sync" report will consist of its initial character, then 8 hex characters which are the
    encoder count associated with the current rotor sync pulse, then the two "end" characters.
    
    All reports will be transmitted only in response to a "enquiry" command which will be sent by
    the host computer when it is ready to receive a new report.
    
    When a sync pulse is detected, the unit will read the quadrature encoder count and save it until
    the next "enquiry" command is received from the host computer.  If there is a sync encoder count
    when the enquiry command is received, then the sync report will be sent. If there is no sync
    encoder count when the enquiry command is received, then the "data" report will be sent.
    
    This program was written by Roger P. Ries ---- February 3, 2009
    
    Revision History :
    
    February 9, 2009 --- (no version number change) --- I found that my mechanical test setup (which
    consists of an encoder, pulley, framework, etc. supplied by BalanStar, plus a PITTMAN DC motor
    and its pulley (supplied by Ries Labs, Inc.) came to a stop (when the DC power to the motor was
    turned "off") that there was (very seldom) enough time for the system to obtain two "RSYNC" events
    before the motion stopped. I decided that this might also be true for some of BalanStar's systems,
    and that this would render the angle readout inoperative.  To prevent this, I modified the angle
    readout sensor's firmware so that it would be obtaining and recording the needed RSYNC events
    on a continuous basis during the balance run -- and so that up to two of the most recent RSYNC
    events are stored in the sensor.  When the run ends, and the anglular position sensor is "connected"
    to the HBBS host computer, it will already have the two most recent RSYNC positions available for
    the HBBS host software.  If more RSYNC events occur before the rotation slows to a stop, these will
    be sent to and used by the HBBS host software -- so these changes will not compromise performance
    when a longer "coast down" period is available.
    
    October 16, 2009 -- Version 1.01 -- Testing at BalanStar discovered a problem using the angle
    sensor above about 4600 RPM.  This version changes the baud rate used by the angle sensor to
    38400 Bits / Second.
    
    Copyright 2009 --- Ries Labs, Inc. --- All rights reserved.
 */

#pragma option v
#pragma option -l
#define NOLONG /* don't use any of the compiler's built in support for long math */
#include "hbbs-sbc.h"
#include "chars.h"   
#include "16F876.h"  // this program is currently designed to work with the PIC16F876 MCU
#pragma option +l

union ul2b CapCnt;         // timer #1 count for the most recent input capture event
struct b4 EncCnt;          // the most recent value read from the quadrature encoder
struct b4 NewSyncCount;    // the most recent "sync" quadrature encoder count
struct b4 SavedSyncCount1; // the most recent saved "sync" quadrature encoder count
struct b4 SavedSyncCount2; // the next most recent saved "sync" quadrature encoder count
int CmdChar;               // Command Character -- received from the host computer

/* declare boolean variables */
bits flags;                    /* flag (bits) register */
#define REPORT_SVC        0   // becomes TRUE when the report is being transmitted
#define HAS_SYNC_CNT      1   // becomes TRUE when a sync encoder count has been obtained, and
                              // becomes FALSE when it has been saved to SyncCount1;
#define HAS_SYNC_CNT1     2   // becomes TRUE when a sync encoder count #1 has been recorded and
                              // becomes FALSE when the sync encoder count #1 has been transmitted.
#define HAS_SYNC_CNT2     3   // becomes TRUE when a sync encoder count #2 has been recorded and
                              // becomes FALSE when the sync encoder count #2 has been transmitted.
#define TIMER1_OVERFLOW   4   // becomes TRUE when a timer1 overflow has occurred
#define RESET_OCCURRED    5   // becomes TRUE when a reset has occurred, FALSE when reported

char ReportBufr[ 12 ];        // an initial character, 8 hex data characters, 2 end characters, and a null char */
int ReportBufrIndex;          // index into the report -- used when creating the report and also when sending it */


const char Signon0[] = "HBBS Angular Position Sensor ----- Version 1.02 ------- LRD = 22 OCT 2009\r\n";
const char Signon1[] = "Copyright 2009 ------------ Ries Labs, Inc. -------- All Rights Reserved.\r\n";
const char HexTbl[] = "0123456789ABCDEF";

/*  This interrupt is caused by input capture #1 -- which operates from Timer #1
    The input capture value is read, but ignored (i.e. not used by the program).
    
    This interrupt can also be caused by Timer #1 overflow.  Timer #1 overflow
    should occur at a 75 Hz rate. This part of the interrupt is used as part of
    a COPS (computer operating properly system -- or "watchdog timer") and also
    provides an external indication that the microcontroller is operating, as
    a square wave output signal (MCU activity signal) at pin #15 of the micro-
    controller.
    
    Input capture occurs when the Rotor Sync Pulse derived from the Smart Eye
    optical sensor is received.  The input capture register value is not used
    for anything by the current firmware.  The input capture interrupt is just
    a convenient way to trigger on the sync pulse and have the ability to trigger
    on a choice of positive or negative edge sensitive triggering (although it is
    expected that only "rising" edge triggering will be used because the rising
    edge of the rotor sync pulse is what is effective in the context of the HBBS
    "main" circuit board.
    
    During the phase where the operator is manually positioning the rotor to the
    desired angular position, the "active" edge of the rotor sync pulse will be
    positive going for one direction of rotation and negative going for the other
    direction of rotation -- so it might become necessary (or at least desirable)
    to be able to sense either edge polarity.  It is expected that the rotor sync
    pulses can be safely ignored during this phase of operation (i.e. during the
    manual positioning phase), so this capability is present in the design on a
    "just in case it is needed" basis.  */
void __INT()
{
	bits t;

	SaveContext();
	t = PIR1;  // read and save the contents of the PIR1 register
	if ( t.CCP1IF ) // input capture event occurred (possible "sync" pulse received)
	{
		/* read the quadrature encoder count that corresponds to the sync pulse and save it
		   in NewSyncCount.  Also set the HAS_SYNC_CNT flag TRUE */
		/* NOTE: read the encoder counter and save it to SyncCount */
		PORTC.SEL1 = 0; /* select MSB of the counter */
		PORTC.SEL2 = 1;
		TRISB = ALL_INPUT; /* change the port B bits to be all input bits */
		PORTC.ENBLN = 0;  /* enable the output of the encoder -- this also "latches" the encoder count */
		NOP();
		NOP();
		NewSyncCount.hhb = PORTB; /* read MSB of the counter */
		PORTC.SEL1 = 1;  /* select high middle byte of the counter */
		PORTC.SEL2 = 1;
		NOP();
		NOP();
		NewSyncCount.hmb = PORTB; /* read high middle byte of the counter */
		PORTC.SEL1 = 0;  /* select low middle byte of the counter */
		PORTC.SEL2 = 0;
		NOP();
		NOP();
		NewSyncCount.lmb = PORTB; /* read low middle byte of the counter */
		PORTC.SEL1 = 1; /* select LSB of the counter */
		PORTC.SEL2 = 0;
		NOP();
		NOP();
		NewSyncCount.llb = PORTB; /* read LSB of the counter */
		PORTC.ENBLN = 1; /* disable the output of the encoder -- and "un-latch" the encoder count */
		TRISB = ALL_OUTPUT; /* change the port B bits to be all output bits again */
		PORTB = 0;          /* and all of the output bits are programmed low */
		flags.HAS_SYNC_CNT = TRUE;
		/* read and discard the current capture count -- and clear the interrupt flag */
        CapCnt.lo = CCPR1L;
        CapCnt.hi = CCPR1H;
		PIR1.CCP1IF = FALSE;  // clear the interrupt flag
	}
	if ( t.TMR1IF ) /* timer #1 overflow occurred */
	{
		PIR1.TMR1IF = FALSE; /* clear the timer #1 overflow interrupt flag */
		PORTC.SPRC4 = !PORTC.SPRC4; /* toggle this pin (MCU pin 15) to show MCU timer overlow interrupt activity */
		/* this pin will show a 37.5 Hz square wave during normal operation of the MCU */
		flags.TIMER1_OVERFLOW = TRUE;
	}
	RestoreContext();
}

/*  Serial Interface Routines */

/*  return TRUE if TXREG is empty (TXSTA.TRMT = TRUE) */
int TransmitStatusSci( void )
{
	return( TXSTA.TRMT );
}

void TransmitCharSci( char c )
{
    TXREG = c;  /* just send the character */
}

void TransmitCharWaitSci( char c )
{
    while( !TransmitStatusSci() );  /* wait (if necessary) till TXREG is empty (TRMT = 1) */
    TXREG = c;  /* then send the character */
}

int ReceiveStatusSci( void ) /* report the status of the serial input port */
{
	if ( RCSTA.OERR == TRUE )   /* serial receiver overrun error detected */
	{
		/* ignore the overrun error -- but clear the overrun error -- because an overrun
		   error will cause the receiver to be inhibited from further reception */
		RCSTA.CREN = 0;         /* turn the receive enable bit "off" */
		RCSTA.CREN = 1;         /* turn the receive enable bit back "on" */
		return FALSE;
	}
	return PIR1.RCIF;  /* return the value of the receive interrupt flag (receive ready status bit) */
}

int ReceiveCharSci( void )   /* get a character from the serial input port */
{
    /* read the received character (will clear the RXRDY status bit if RCREG becomes empty) */
    return RCREG;                /* return the received character */
}

#if 0  /* not used by this version of the firmware */
int ReceiveCharWaitSci( void )   /* get a character from the serial input port */
{
    while( ReceiveStatusSci() == FALSE ); /* wait until a character has been received */
    /* read the received character (will clear the RXRDY status bit if RCREG becomes empty) */
    return RCREG;                /* return the received character */
}
#endif

/*  routines to send the signon message */
void SendMsgSci( char far * ptr )      /* Print a (null terminated string) message from ROM */
{
	char pmc;
	
    while( 1 )
    {
    	pmc = *ptr++;
    	if ( pmc == 0 ) return;
		TransmitCharWaitSci( pmc );
	}
}

/*  send the signon message to the host computer system. */
void SendSignonMsgSci( void )
{
    SendMsgSci( Signon0 );
    SendMsgSci( Signon1 );
}

/*  VarsInit() --- initialize the system variables */
/*  note: it currently looks to me like the startup code does not
    initialize the variables to zero.  Be sure that all important
    variables are initialized before using them -- do not assume
    that they are initialized to zero on startup */
void VarsInit( void )
{
    flags = 0; /* set all flags to FALSE */
    flags.RESET_OCCURRED = TRUE; /* except the "reset occurred" flag */
}

/*  System Initialization Routine.  This routine is called FIRST at power up and/or
    whenever a reset of any kind occurs (including 	WARM_START and COLD_START commands, etc.)
    This routine is also called if the Watchdog Timer times out or if a "brown
    out" occurs.  */
void SysInit( void )
{
	// first be sure everything is set to the RESET condition
	OPTION = 0xff; // this is "OPTION_REG" in the Microchip data sheets
	// portb pullups are disabled, interrupt on rising edge of RB0/INT pin, timer 0 clock
	// source is RA4/T0CKI pin, timer 0 triggers on falling edge of RA4/T0CKI, prescaler
	// is assigned to the watchdog timer, prescaler divides by 128 (2.304 to 4.224 second
	// watchdog time out time)
	INTCON = 0x00;
	PIE1 = 0x00; // disable many periperal interrupts
	PIR1 = 0x00; // clear pending peripheral interrupts
	PIE2 = 0x00; // disable other peripheral interrupts
	PIR2 = 0x00; // clear pending peripheral interrupts
	PCON = 0x00; // clear Power On Reset and Brown Out Reset bits
	PORTA = 0x00;
	TRISA = 0xff;
	PORTB = 0x00;
	TRISB = 0xff;
	PORTC = 0x00;
	TRISC = 0xff;
	EECON1 = 0x00;
	T1CON = 0x00;
	T2CON = 0x00;
	CCP1CON = 0x00;
	CCP2CON = 0x00;
	SSPSTAT = 0x00;
	SSPCON = 0x00;
	SSPCON2 = 0x00;
	ADCON0 = 0x00;   // we are not using the ADC -- it is turned "OFF"
	ADCON1 = 0x00;
// set up the peripherals and ports according to this unit
#if ( BR_HIGH == TRUE )
	TXSTA = 0x26; // transmit enabled, 8 bit mode, asynchronous mode, high speed setup
#else
	TXSTA = 0x22; // transmit enabled, 8 bit mode, asynchronous mode, low speed setup
#endif
	RCSTA = 0x90; // receiver is enabled, 8 bit mode, continuous receive enabled, address detection disabled, errors cleared
	TRISA = TRISA_VAL;
	PORTA = PORTA_IV;
	TRISB = TRISB_IV;
	PORTB = PORTB_IV;
	TRISC = TRISC_VAL;
	PORTC = PORTC_IV;
//	SPBRG = BR9600;      // set the serial port baud rate
	SPBRG = BR38400;     // set the serial port baud rate
	RCSTA.SPEN = TRUE;   // enable async serial port operation
	TXSTA.TXEN = TRUE;   // set transmit enable
	RCSTA.CREN = TRUE;   // set receive enable
	T1CON.TMR1ON = TRUE; // enable timer #1 (with above, timer runs at Fosc / 4)
	// set up timer #1 with capture/compare unit #1 for an input capture function on every rising edge
	CCP1CON = 0x05;      // CCP1 used in input capture mode, every rising edge
	VarsInit();          /* initialize the system variables */
#if 1  /* set to 0 when testing using MPC Simulator --- set to 1 for normal operation */
	INTCON.PEIE = TRUE; // peripheral interrupt enable
	PIE1.CCP1IE = TRUE; // CCP1 interrupt enable
	PIE1.TMR1IE = TRUE; // Timer #1 overflow interrupt enable
	INTCON.GIE = TRUE;  // global interrupt enable
#endif
}

/* routines used to generate and transmit the reports that are sent from
   this system to the HBBS host PC */

/* convert a numeric nybble value to the corresponding HEX character.
   convert 0 to '0', 1 to '1', ... 10 to 'A', 11 to 'B', 12 to 'C', 13 to 'D', 14 to 'E', 15 to 'F' */  
char HexToAscii( unsigned int v )
{
	return( HexTbl[ v ] );
}

/* convert a byte of data into the corresponding two HEX characters and put them into the report buffer */
void BufrHexByte( unsigned int b )
{
    unsigned int c;           /* utility variable */

    c = b >> 4;
    c = c & 0x0f;
    c = HexToAscii( c );
    ReportBufr[ ReportBufrIndex++ ] = c;
    c = b & 0x0f;
    c = HexToAscii( c );
    ReportBufr[ ReportBufrIndex++ ] = c;
}
/* convert a word (16 bits) of data into the corresponding four HEX characters and put them into the
   report buffer */
void BufrHexWord( unsigned long w )
{
	union ul2b a;
	
	a.ul = w;
	BufrHexByte( a.hi );
	BufrHexByte( a.lo );
}

/* put the ASCII character "C" into the report buffer */
void BufrChar( char c )
{
	ReportBufr[ ReportBufrIndex++ ] = c; /* 1 char */
}

/* prepare a report.  Reports are sent in response to the ENQUIRY host command.
   There are currently two types of reports which can be sent:
   1.) report zero -- contains encoder count which corresponds to the most recent rotor sync pulse.
       Note that this report is sent at the first opportunity (i.e. first ENQUIRY command received
       after the sync pulse. The report is sent once and then cancelled.
   2.) report one  -- read and send the current encoder count.
       Note that this report is sent when there is no rotor sync pulse report waiting to be sent.
   
   When the ENQUIRY command is received, send the rotor sync report (if one is waiting to be sent).
   If no rotor sync report is waiting, read the current encoder count and send it to the host PC. */
void PrepareReport( void )
{
	struct b4 Count;

	ReportBufrIndex = 0; /* set index to zero to start the report */
	/* send any saved sync counts as the first priority -- sending the older saved sync count
	   first (if it exists), etc.  If there are no saved sync counts, then send the current
	   (position) encoder count */
	if ( flags.HAS_SYNC_CNT2 == TRUE ) /* if a sync count is saved in #2, send it */
	{
		INTCON.GIE = FALSE;  /* disable interrupts using global interrupt enable */
		Count.hhb = SavedSyncCount2.hhb;
		Count.hmb = SavedSyncCount2.hmb;
		Count.lmb = SavedSyncCount2.lmb;
		Count.llb = SavedSyncCount2.llb;
		flags.HAS_SYNC_CNT2 = FALSE;
		INTCON.GIE = TRUE;  /* re-enable interrupts using global interrupt enable */
		BufrChar( '#' ); /* start character for "sync count" reports */
	}
	else
	{
		if ( flags.HAS_SYNC_CNT1 == TRUE ) /* if a sync count is saved in #1, send it */
		{
			INTCON.GIE = FALSE;  /* disable interrupts using global interrupt enable */
			Count.hhb = SavedSyncCount1.hhb;
			Count.hmb = SavedSyncCount1.hmb;
			Count.lmb = SavedSyncCount1.lmb;
			Count.llb = SavedSyncCount1.llb;
			flags.HAS_SYNC_CNT1 = FALSE;
			INTCON.GIE = TRUE;  /* re-enable interrupts using global interrupt enable */
			BufrChar( '#' ); /* start character for "sync count" reports */
		}
		else /* have no saved sync counts --- read and send the current encoder count (i.e. the rotor position) */
		{
			INTCON.GIE = FALSE;  /* disable interrupts using global interrupt enable */
			/* read the current encoder count into Count */
			PORTC.SEL1 = 0;     /* select MSB of the counter */
			PORTC.SEL2 = 1;
			TRISB = ALL_INPUT;  /* change the port B bits to be all input bits */
			PORTC.ENBLN = 0;    /* enable the output of the encoder -- this also "latches" the encoder count */
			NOP();
			NOP();
			Count.hhb = PORTB;  /* read MSB of the counter */
			PORTC.SEL1 = 1;     /* select high middle byte of the counter */
			PORTC.SEL2 = 1;
			NOP();
			NOP();
			Count.hmb = PORTB;  /* read high middle byte of the counter */
			PORTC.SEL1 = 0;     /* select low middle byte of the counter */
			PORTC.SEL2 = 0;
			NOP();
			NOP();
			Count.lmb = PORTB;  /* read low middle byte of the counter */
			PORTC.SEL1 = 1;     /* select LSB of the counter */
			PORTC.SEL2 = 0;
			NOP();
			NOP();
			Count.llb = PORTB;  /* read LSB of the counter */
			PORTC.ENBLN = 1;    /* disable the output of the encoder -- and "un-latch" the encoder count */
			INTCON.GIE = TRUE;  /* re-enable interrupts using global interrupt enable */
			TRISB = ALL_OUTPUT; /* change the port B bits to be all output bits again */
			PORTB = 0;          /* and all of the output bits are programmed low */
			/* prepare the "current encoder count" report */
			BufrChar( '*' );  /* start character for "encoder count" reports */
		}
	}
	BufrHexByte( Count.hhb ); /* MSB of the count */
	BufrHexByte( Count.hmb );
	BufrHexByte( Count.lmb );
	BufrHexByte( Count.llb ); /* LSB of the count */
	/* put the two "end characters" into the report */
	BufrChar( ASCCR ); /* 1 char -- carraige return */
	BufrChar( ASCLF ); /* 1 char -- line feed */
	BufrChar( 0 );     /* terminate the print report string (this char is not sent) */
	ReportBufrIndex = 0; /* set index to zero -- used for sending the report */
	flags.REPORT_SVC = TRUE; // cause the report to start being sent
}

void ReportService( void )
{
	/* test for the end of the report */
	if ( ReportBufr[ ReportBufrIndex ] == 0 )
	{
		flags.REPORT_SVC = FALSE; /* end of report, clear this flag */
		ReportBufrIndex = 0;      /* effectively clears the report buffer */
		return; /* then return -- don't send anything more */
	}
	if ( TransmitStatusSci( ) == TRUE ) TransmitCharSci( ReportBufr[ ReportBufrIndex++ ] );
}

void main( void )
{
	SysInit();             /* initialize the system to start operation */

	while( 1 )   /* "Do Forever" */
	{
		/* this pin will show a fairly high speed (frequency may vary at times) square wave output
		   that serves as the "MCU Main Loop activity signal" */
		PORTC.SPRC5 = !PORTC.SPRC5; /* toggle this pin (MCU pin 16) to show MCU main loop activity */
		/* if a report being send is not completed */
		if ( flags.REPORT_SVC == TRUE ) ReportService();
		/* save the sync counts for later transmission */
		if ( flags.HAS_SYNC_CNT == TRUE ) /* a new sync count was obtained */
		{
			flags.HAS_SYNC_CNT = FALSE;
			if ( flags.HAS_SYNC_CNT1 == TRUE ) /* a value is saved in #1, which has not yet been sent to the host */
			{
				/* save the "saved and un-sent" sync count #1 to sync count #2 */
				/* note: this might over-write a saved and un-sent sync count #2 -- but this is no problem */
				SavedSyncCount2.hhb = SavedSyncCount1.hhb;
				SavedSyncCount2.hmb = SavedSyncCount1.hmb;
				SavedSyncCount2.lmb = SavedSyncCount1.lmb;
				SavedSyncCount2.llb = SavedSyncCount1.llb;
				flags.HAS_SYNC_CNT2 = TRUE;
			}
			/* save the new sync count to sync count #1 */
			SavedSyncCount1.hhb = NewSyncCount.hhb;
			SavedSyncCount1.hmb = NewSyncCount.hmb;
			SavedSyncCount1.lmb = NewSyncCount.lmb;
			SavedSyncCount1.llb = NewSyncCount.llb;
			flags.HAS_SYNC_CNT1 = TRUE;
		}
		/* process any commands received from the host computer */
		if ( ReceiveStatusSci() == TRUE ) /* something received from the host computer? */
		{
			CmdChar = ReceiveCharSci(); /* get what was received */
			switch( CmdChar )
			{
				case ENQUIRY :	    /* the command character was the enquiry command */
				PrepareReport();
				break;
				                    
				case SEND_SIGNON :  /* the command character was to send the signon message */
				SendSignonMsgSci();
				break;
				
				case REPORT_RESET : /* the command character was to report if a reset occurred */
				if ( flags.RESET_OCCURRED == TRUE )
				{
					TransmitCharWaitSci( '1' );
					flags.RESET_OCCURRED = FALSE;
				}
				else TransmitCharWaitSci( '0' );
				break;
				
				case COLD_START :
				INTCON.GIE = FALSE; /* disable interrupts using global interrupt enable */
#if USE_WDT == TRUE
				SLEEP(); /* force a WDT reset */
#else
				main();
#endif
				break;
				
				case WARM_START :
				INTCON.GIE = FALSE; /* disable interrupts using global interrupt enable */
				main();
				break;
				
				case IDENTIFY_VER : /* HBBS host command to identify the firmware version */
				TransmitCharWaitSci( MY_VERSION );
				break;
				
				case IDENTIFY_DEV :  /* HBBS host command to identify this device */
				TransmitCharWaitSci( MY_IDENTITY );
				break;
				
				default :           /* anything else is an invalid command and should be ignored */
				break;
			}
		}
#if USE_WDT == TRUE
		if ( flags.TIMER1_OVERFLOW == TRUE )
		{
			flags.TIMER1_OVERFLOW = FALSE;
			CLRWDT();
		}
#endif
	}
}
