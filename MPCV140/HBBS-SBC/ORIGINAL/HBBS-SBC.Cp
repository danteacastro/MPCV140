#line 1 "C:/Users/Data/Desktop/HBBS-SBC/HBBS-SBC.C"
#pragma option v
#pragma option -l
#line 1 "c:/users/data/desktop/hbbs-sbc/hbbs-sbc.h"
#line 8 "c:/users/data/desktop/hbbs-sbc/hbbs-sbc.h"
enum BOOL
{
 FALSE,
 TRUE
};
#pragma __CONFIG @ 0x2007 = CP_ON | DP_ON | BODEN | DEBUG | WDTE | FOSC1;
#line 80 "c:/users/data/desktop/hbbs-sbc/hbbs-sbc.h"
struct b2
{
 int lo;
 int hi;
};

union ul2b
{
 unsigned long ul;
 struct b2 b;
};
#line 98 "c:/users/data/desktop/hbbs-sbc/hbbs-sbc.h"
struct b3
{
 unsigned int llb;
 unsigned int lmb;
 unsigned int hmb;
};
#line 111 "c:/users/data/desktop/hbbs-sbc/hbbs-sbc.h"
struct b4
{
 unsigned int llb;
 unsigned int lmb;
 unsigned int hmb;
 unsigned int hhb;
};
#line 1 "c:/users/data/desktop/hbbs-sbc/chars.h"
#line 1 "c:/users/data/desktop/hbbs-sbc/16f876.h"
#pragma has PIC14;
#pragma has PIC16F876;
#pragma vector __RESET @ 0x0000;
#pragma vector __INT @ 0x000B;
#pragma memory RAM register [NOBANKSIZE] @ NOBANKSTART;
#pragma memory RAM bank0 [B0SIZE] @ B0START;
#pragma memory RAM bank1 [B1SIZE] @ B1START;
#pragma memory RAM bank2 [B2SIZE] @ B2START;
#pragma memory RAM bank3 [B3SIZE] @ B3START;
#line 109 "c:/users/data/desktop/hbbs-sbc/16f876.h"
char temp_WREG @ 0x7F,0xFF,0x17F,0x1FF;
char __WImage @ 0x7E,0xFE,0x17E,0x1FE;
char __FSRImage @ 0x7D,0xFD,0x17D,0x1FD;

char temp_WImage @ 0x20;
char temp_STATUS @ 0x21;
char temp_PCLATH @ 0x22;
char temp_FSR @ 0x23;
char temp_FSRImage @ 0x24;
#line 134 "c:/users/data/desktop/hbbs-sbc/16f876.h"
registerw WREG;
#pragma portrw INDF @ 0x00,0x80,0x100,0x180;
#pragma portrw TMR0 @ 0x01,0x101;
#pragma portrw PCL @ 0x02,0x82,0x102,0x182;
#pragma portrw STATUS @ 0x03,0x83,0x103,0x183;
#pragma portrw FSR @ 0x04,0x84,0x104,0x184;
#pragma portrw PORTA @ 0x05;
#pragma portrw PORTB @ 0x06,0x106;
#pragma portrw PORTC @ 0x07;
#pragma portrw PORTD @ 0x08;
#pragma portrw PORTE @ 0x09;
#pragma portrw PCLATH @ 0x0A,0x8A,0x10A,0x18A;
#pragma portrw INTCON @ 0x0B,0x8B,0x10B,0x18B;
#pragma portrw PIR1 @ 0x0C;
#pragma portrw PIR2 @ 0x0D;
#pragma portrw TMR1L @ 0x0E;
#pragma portrw TMR1H @ 0x0F;
#pragma portrw T1CON @ 0x10;
#pragma portrw TMR2 @ 0x11;
#pragma portrw T2CON @ 0x12;
#pragma portrw SSPBUF @ 0x13;
#pragma portrw SSPCON @ 0x14;
#pragma portrw CCPR1L @ 0x15;
#pragma portrw CCPR1H @ 0x16;
#pragma portrw CCP1CON @ 0x17;
#pragma portrw RCSTA @ 0x18;
#pragma portrw TXREG @ 0x19;
#pragma portrw RCREG @ 0x1A;
#pragma portrw CCPR2L @ 0x1B;
#pragma portrw CCPR2H @ 0x1C;
#pragma portrw CCP2CON @ 0x1D;
#pragma portrw ADRESH @ 0x1E;
#pragma portrw ADCON0 @ 0x1F;
#pragma portrw OPTION @ 0x81,0x181;
#pragma portrw TRISA @ 0x85;
#pragma portrw TRISB @ 0x86,0x186;
#pragma portrw TRISC @ 0x87;
#pragma portrw PIE1 @ 0x8C;
#pragma portrw PIE2 @ 0x8D;
#pragma portrw PCON @ 0x8E;
#pragma portrw SSPCON2 @ 0x91;
#pragma portrw PR2 @ 0x92;
#pragma portrw SSPADD @ 0x93;
#pragma portrw SSPSTAT @ 0x94;
#pragma portrw TXSTA @ 0x98;
#pragma portrw SPBRG @ 0x99;
#pragma portrw ADRESL @ 0x9E;
#pragma portrw ADCON1 @ 0x9F;
#pragma portrw EEDATA @ 0x10C;
#pragma portrw EEADR @ 0x10D;
#pragma portrw EEDATH @ 0x10E;
#pragma portrw EEADRH @ 0x10F;
#pragma portrw EECON1 @ 0x18C;
#pragma portrw EECON2 @ 0x18D;
#line 390 "c:/users/data/desktop/hbbs-sbc/16f876.h"
 org 4
 movwf temp_WREG ;goes to 0x7F 0004h
 swapf STATUS,W ; 0005h
 clrf STATUS ; 0006h
 movwf temp_STATUS ;Save STATUS 0007h
 movf PCLATH, W ; 0008h
 movwf temp_PCLATH ;Save PCLATH 0009h
 clrf PCLATH ;Clear PCLATH 000Ah
#pragma memory ROM [MAXROM - 0x000E] @ 0x000E;
#line 404 "c:/users/data/desktop/hbbs-sbc/16f876.h"
 MACRO PUSH
 movf __WImage,W ;
 movwf temp_WImage ;Save __WImage
 movf FSR,W ;
 movwf temp_FSR ;Save FSR
 movf __FSRImage,W ;
 movwf temp_FSRImage ;Save __FSRImage
 ENDM
#line 437 "c:/users/data/desktop/hbbs-sbc/16f876.h"
 MACRO POP
 CLRF STATUS
 MOVF temp_FSRImage, W
 MOVWF __FSRImage
 MOVF temp_PCLATH, W
 MOVWF PCLATH
 MOVF temp_WImage, W
 MOVWF __WImage
 MOVF temp_FSR, W
 MOVWF FSR
 SWAPF temp_STATUS, W
 MOVWF STATUS ; 5  restored
 SWAPF temp_WREG,F
 SWAPF temp_WREG,W ;W restored
 ENDM
#pragma option +l
#line 85 "C:/Users/Data/Desktop/HBBS-SBC/HBBS-SBC.C"
union ul2b CapCnt;
struct b4 EncCnt;
struct b4 NewSyncCount;
struct b4 SavedSyncCount1;
struct b4 SavedSyncCount2;
int CmdChar;


bits flags;










char ReportBufr[ 12 ];
int ReportBufrIndex;


const char Signon0[] = "HBBS Angular Position Sensor ----- Version 1.02 ------- LRD = 22 OCT 2009\r\n";
const char Signon1[] = "Copyright 2009 ------------ Ries Labs, Inc. -------- All Rights Reserved.\r\n";
const char HexTbl[] = "0123456789ABCDEF";
#line 139 "C:/Users/Data/Desktop/HBBS-SBC/HBBS-SBC.C"
void __INT()
{
 bits t;

 SaveContext();
 t = PIR1;
 if ( t. 2  )
 {
#line 150 "C:/Users/Data/Desktop/HBBS-SBC/HBBS-SBC.C"
 PORTC. 0  = 0;
 PORTC. 1  = 1;
 TRISB =  0xFF ;
 PORTC. 3  = 0;
 NOP();
 NOP();
 NewSyncCount.hhb = PORTB;
 PORTC. 0  = 1;
 PORTC. 1  = 1;
 NOP();
 NOP();
 NewSyncCount.hmb = PORTB;
 PORTC. 0  = 0;
 PORTC. 1  = 0;
 NOP();
 NOP();
 NewSyncCount.lmb = PORTB;
 PORTC. 0  = 1;
 PORTC. 1  = 0;
 NOP();
 NOP();
 NewSyncCount.llb = PORTB;
 PORTC. 3  = 1;
 TRISB =  0x00 ;
 PORTB = 0;
 flags. 1  = TRUE;

 CapCnt.lo = CCPR1L;
 CapCnt.hi = CCPR1H;
 PIR1. 2  = FALSE;
 }
 if ( t. 0  )
 {
 PIR1. 0  = FALSE;
 PORTC. 4  = !PORTC. 4 ;

 flags. 4  = TRUE;
 }
 RestoreContext();
}




int TransmitStatusSci( void )
{
 return( TXSTA. 1  );
}

void TransmitCharSci( char c )
{
 TXREG = c;
}

void TransmitCharWaitSci( char c )
{
 while( !TransmitStatusSci() );
 TXREG = c;
}

int ReceiveStatusSci( void )
{
 if ( RCSTA. 1  == TRUE )
 {
#line 216 "C:/Users/Data/Desktop/HBBS-SBC/HBBS-SBC.C"
 RCSTA. 4  = 0;
 RCSTA. 4  = 1;
 return FALSE;
 }
 return PIR1. 5 ;
}

int ReceiveCharSci( void )
{

 return RCREG;
}
#line 239 "C:/Users/Data/Desktop/HBBS-SBC/HBBS-SBC.C"
void SendMsgSci( char far * ptr )
{
 char pmc;

 while( 1 )
 {
 pmc = *ptr++;
 if ( pmc == 0 ) return;
 TransmitCharWaitSci( pmc );
 }
}


void SendSignonMsgSci( void )
{
 SendMsgSci( Signon0 );
 SendMsgSci( Signon1 );
}
#line 263 "C:/Users/Data/Desktop/HBBS-SBC/HBBS-SBC.C"
void VarsInit( void )
{
 flags = 0;
 flags. 5  = TRUE;
}
#line 273 "C:/Users/Data/Desktop/HBBS-SBC/HBBS-SBC.C"
void SysInit( void )
{

 OPTION = 0xff;




 INTCON = 0x00;
 PIE1 = 0x00;
 PIR1 = 0x00;
 PIE2 = 0x00;
 PIR2 = 0x00;
 PCON = 0x00;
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
 ADCON0 = 0x00;
 ADCON1 = 0x00;


 TXSTA = 0x26;
#line 309 "C:/Users/Data/Desktop/HBBS-SBC/HBBS-SBC.C"
 RCSTA = 0x90;
 TRISA =  0x00 ;
 PORTA =  0x00 ;
 TRISB =  0x00 ;
 PORTB =  0x00 ;
 TRISC =  0x84 ;
 PORTC =  0x48 ;

 SPBRG =  7 ;
 RCSTA. 7  = TRUE;
 TXSTA. 5  = TRUE;
 RCSTA. 4  = TRUE;
 T1CON. 0  = TRUE;

 CCP1CON = 0x05;
 VarsInit();

 INTCON. 6  = TRUE;
 PIE1. 2  = TRUE;
 PIE1. 0  = TRUE;
 INTCON. 7  = TRUE;

}
#line 338 "C:/Users/Data/Desktop/HBBS-SBC/HBBS-SBC.C"
char HexToAscii( unsigned int v )
{
 return( HexTbl[ v ] );
}


void BufrHexByte( unsigned int b )
{
 unsigned int c;

 c = b >> 4;
 c = c & 0x0f;
 c = HexToAscii( c );
 ReportBufr[ ReportBufrIndex++ ] = c;
 c = b & 0x0f;
 c = HexToAscii( c );
 ReportBufr[ ReportBufrIndex++ ] = c;
}
#line 358 "C:/Users/Data/Desktop/HBBS-SBC/HBBS-SBC.C"
void BufrHexWord( unsigned long w )
{
 union ul2b a;

 a.ul = w;
 BufrHexByte( a.hi );
 BufrHexByte( a.lo );
}


void BufrChar( char c )
{
 ReportBufr[ ReportBufrIndex++ ] = c;
}
#line 383 "C:/Users/Data/Desktop/HBBS-SBC/HBBS-SBC.C"
void PrepareReport( void )
{
 struct b4 Count;

 ReportBufrIndex = 0;
#line 391 "C:/Users/Data/Desktop/HBBS-SBC/HBBS-SBC.C"
 if ( flags. 3  == TRUE )
 {
 INTCON. 7  = FALSE;
 Count.hhb = SavedSyncCount2.hhb;
 Count.hmb = SavedSyncCount2.hmb;
 Count.lmb = SavedSyncCount2.lmb;
 Count.llb = SavedSyncCount2.llb;
 flags. 3  = FALSE;
 INTCON. 7  = TRUE;
 BufrChar( '#' );
 }
 else
 {
 if ( flags. 2  == TRUE )
 {
 INTCON. 7  = FALSE;
 Count.hhb = SavedSyncCount1.hhb;
 Count.hmb = SavedSyncCount1.hmb;
 Count.lmb = SavedSyncCount1.lmb;
 Count.llb = SavedSyncCount1.llb;
 flags. 2  = FALSE;
 INTCON. 7  = TRUE;
 BufrChar( '#' );
 }
 else
 {
 INTCON. 7  = FALSE;

 PORTC. 0  = 0;
 PORTC. 1  = 1;
 TRISB =  0xFF ;
 PORTC. 3  = 0;
 NOP();
 NOP();
 Count.hhb = PORTB;
 PORTC. 0  = 1;
 PORTC. 1  = 1;
 NOP();
 NOP();
 Count.hmb = PORTB;
 PORTC. 0  = 0;
 PORTC. 1  = 0;
 NOP();
 NOP();
 Count.lmb = PORTB;
 PORTC. 0  = 1;
 PORTC. 1  = 0;
 NOP();
 NOP();
 Count.llb = PORTB;
 PORTC. 3  = 1;
 INTCON. 7  = TRUE;
 TRISB =  0x00 ;
 PORTB = 0;

 BufrChar( '*' );
 }
 }
 BufrHexByte( Count.hhb );
 BufrHexByte( Count.hmb );
 BufrHexByte( Count.lmb );
 BufrHexByte( Count.llb );

 BufrChar(  0x0d  );
 BufrChar(  0x0a  );
 BufrChar( 0 );
 ReportBufrIndex = 0;
 flags. 0  = TRUE;
}

void ReportService( void )
{

 if ( ReportBufr[ ReportBufrIndex ] == 0 )
 {
 flags. 0  = FALSE;
 ReportBufrIndex = 0;
 return;
 }
 if ( TransmitStatusSci( ) == TRUE ) TransmitCharSci( ReportBufr[ ReportBufrIndex++ ] );
}

void main( void )
{
 SysInit();

 while( 1 )
 {
#line 481 "C:/Users/Data/Desktop/HBBS-SBC/HBBS-SBC.C"
 PORTC. 5  = !PORTC. 5 ;

 if ( flags. 0  == TRUE ) ReportService();

 if ( flags. 1  == TRUE )
 {
 flags. 1  = FALSE;
 if ( flags. 2  == TRUE )
 {


 SavedSyncCount2.hhb = SavedSyncCount1.hhb;
 SavedSyncCount2.hmb = SavedSyncCount1.hmb;
 SavedSyncCount2.lmb = SavedSyncCount1.lmb;
 SavedSyncCount2.llb = SavedSyncCount1.llb;
 flags. 3  = TRUE;
 }

 SavedSyncCount1.hhb = NewSyncCount.hhb;
 SavedSyncCount1.hmb = NewSyncCount.hmb;
 SavedSyncCount1.lmb = NewSyncCount.lmb;
 SavedSyncCount1.llb = NewSyncCount.llb;
 flags. 2  = TRUE;
 }

 if ( ReceiveStatusSci() == TRUE )
 {
 CmdChar = ReceiveCharSci();
 switch( CmdChar )
 {
 case  '1'  :
 PrepareReport();
 break;

 case  '2'  :
 SendSignonMsgSci();
 break;

 case  '4'  :
 if ( flags. 5  == TRUE )
 {
 TransmitCharWaitSci( '1' );
 flags. 5  = FALSE;
 }
 else TransmitCharWaitSci( '0' );
 break;

 case  '0'  :
 INTCON. 7  = FALSE;

 SLEEP();
#line 535 "C:/Users/Data/Desktop/HBBS-SBC/HBBS-SBC.C"
 break;

 case  '3'  :
 INTCON. 7  = FALSE;
 main();
 break;

 case  '8'  :
 TransmitCharWaitSci(  '1'  );
 break;

 case  '9'  :
 TransmitCharWaitSci(  '1'  );
 break;

 default :
 break;
 }
 }

 if ( flags. 4  == TRUE )
 {
 flags. 4  = FALSE;
 CLRWDT();
 }

 }
}
