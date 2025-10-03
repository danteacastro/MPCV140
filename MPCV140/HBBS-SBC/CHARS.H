





/*  chars.h  This header file defines some special characters used
    with serial interfaces.

    This program written by Roger P. Ries ----------------- May       24, 1990
    Latest revision date ---------------------------------- October   29, 1996.
    
    Revised: October 30, 2002 --- changed the character sent from the HBBS to
    the host computer from a NULL character to 0xFF.  This should substantially
    reduce the (already very small) phantom signal that is caused by cross-talk
    between the RS-232 driver and the amplifiers in the anti-alias filters.

    Copyright 1990,2002 ---------- Ries Labs, Inc. ---------- All rights reserved.
*/

#define ASCNUL 0x00  /* ASCII Null Character */
#define ASCSOH 0x01  /* ASCII Start of Header */
#define ASCSTX 0x02  /* ASCII Start of Text */
#define ASCETX 0x03  /* ASCII End of Text */
#define ASCEOT 0x04  /* ASCII End of Transmission */
#define ASCENQ 0x05  /* ASCII Enquiry */
#define ASCACK 0x06  /* ASCII Acknowledge */
#define ASCBEL 0x07  /* ASCII Bell */
#define ASCBS  0x08  /* ASCII Back space */
#define ASCHT  0x09  /* ASCII Horizontal tab */
#define ASCLF  0x0a  /* ASCII Line Feed */
#define ASCVT  0x0b  /* ASCII Vertical Tab */
#define ASCFF  0x0c  /* ASCII Form Feed */
#define ASCCR  0x0d  /* ASCII Carraige Return */
#define ASCSO  0x0e  /* ASCII Shift Out */
#define ASCSI  0x0f  /* ASCII Shift In */
#define ASCDLE 0x10  /* ASCII Data Link Escape */
#define ASCXON 0x11  /* ASCII X-ON  */
#define ASCDC1 0x11  /* ASCII Device Control 1 */
#define ASCDC2 0x12  /* ASCII Defice Control 2 */
#define ASCXOF 0x13  /* ASCII X-Off */
#define ASCDC3 0x13  /* ASCII Device Control 3 */
#define ASCDC4 0x14  /* ASCII Device Control 4 */
#define ASCNAK 0x15  /* ASCII Negative Acknowledge */
#define ASCSYN 0x16  /* ASCII Synchronous Idle */
#define ASCETB 0x17  /* ASCII End of Transmission Block */
#define ASCCAN 0x18  /* ASCII Cancel */
#define ASCEM  0x19  /* ASCII End Of Medium */
#define ASCSUB 0x1a  /* ASCII Substitute */
#define ASCESC 0x1b  /* ASCII Escape charater */
#define ASCFS  0x1c  /* ASCII File Seperator */
#define ASCGS  0x1d  /* ASCII Group Seperator */
#define ASCRS  0x1e  /* ASCII Record Seperator */
#define ASCSP  0x20  /* ASCII Space */
#define ASCBLK 0x20  /* ASCII Blank Character */
#define ASCDEL 0x7f  /* ASCII Delete Character */

#define ASCROT 0xff  /* the ASCII character that is sent once every rotation during a run to indicate
                        that the rotor is rotating, and to prevent communications time-out during the
                        run. (this was an ASCII Null character in earlier versions of the firmware and
                        software. */