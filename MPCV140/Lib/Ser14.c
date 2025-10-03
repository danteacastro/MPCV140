#pragma library
#pragma option +l;

/***********************************************************************
        MPC Code Development System
        Serial Comm. Library for 14-bit core PIC16CXX V1.13

                      SERIAL14.LIB

        (c) Copyright 1995   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

   These routines may be adapted for any purpose when
   used with the MPC Code Development System.  No
   warranty is implied or given as to their usability
   for any purpose.
V1.13	AL  28/08/97  Modified parity generating function


***********************************************************************/


//-----------------------------------------------------------------------
void Setup_Async_Mode(registerw SPBRG_value)
{
  SPBRG = SPBRG_value;
  Set_Serial_Pins;
  Set_Async_Mode;

#if defined(ODD_PARITY) || defined(EVEN_PARITY)
  Set_9bit_Tx;
  Set_9bit_Rx;
#else
  Set_8bit_Tx;
  Set_8bit_Rx;
#endif

  Enable_Rx;
  Enable_Tx;
}
//-----------------------------------------------------------------------
void Transmit(registerw SerOutData)
{
    Sent = FALSE;       // Clear 'Sent' flag
    while(!Char_Txd);   // Loop till TXREG empty, assume WDT off

#if defined(ODD_PARITY) || defined(EVEN_PARITY)
    Generate_Parity(SerOutData);
    Parity_Bit_Tx = Parity; // Send parity in bit-9
#endif

    TXREG = SerOutData; // Send data
    Sent = TRUE;        // Character sent
}
//-----------------------------------------------------------------------
char Receive()
{
    Received = FALSE;   // Nothing received yet
    while(!Char_Rxd);   // Loop till char received, assume WDT off

#if defined(ODD_PARITY) || defined(EVEN_PARITY)
    Parity_Err = FALSE;     // Clear parity error flag
    Generate_Parity(RCREG); // Generate parity for received char
    if (Parity != Parity_Bit_Rx) // (Generated != received) parity ?
      {
       Parity_Err = TRUE;   // Not same, set parity error flag
      }
#endif

    Received = TRUE;    // Set 'Received' flag
    return(RCREG);      // Data received
}
//-----------------------------------------------------------------------

#if defined(ODD_PARITY) || defined(EVEN_PARITY)

void Generate_Parity(__data)
{             // __data=hhhhllll   hl hl+1 >>1
 parity= __data;    //             -- ---- ---
 SWAPF(parity);	    //   hhhh  hh  00  01   0
 parity ^= __data;  //  ^llll ^ll  01  10   1
 __data=parity;	    //   ----  --  10  11   1
 RRF(parity);	    //   hhll  hl  11  00   0
 RRF(parity);    	                           
 parity ^= __data;
 parity++;
 RRF(parity);
#ifdef ODD_PARITY   // Odd, not even parity ?
 Parity = ~Parity;  // Then toggle.
#endif
}

#endif
//-----------------------------------------------------------------------

#pragma endlibrary

