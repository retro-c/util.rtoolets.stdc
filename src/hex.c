
/**********************************************************************************
 *   ____      _                    ____
 *  |  _ \ ___| |_ _ __ ___        / ___|
 *  | |_) / _ \ __| '__/ _ \ _____| |
 *  |  _ <  __/ |_| | | (_) |_____| |___
 *  |_| \_\___|\__|_|  \___/       \____|
 *
 *
 *  RTOOLETS - Retro Mini-Tools Collection
 *
 *  Source File
 *
 *  Repository:    <http://source.retro-c.net/util.rtoolets.stdc>
 *  File:          /src/hex.c//
 *  Version:       01.00.00
 *  Environments:  C90
 *  Compliance:    Retro-Frame 1.1
 *  License:       MIT
 *
 *  Copyright (c) 2027 Ingo Boehmer <ingo@retro-leisure.net>
 *
 *  Permission is hereby granted, free of charge, to any person obtaining a copy
 *  of this software and associated documentation files (the "Software"), to deal
 *  in the Software without restriction, including without limitation the rights
 *  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 *  copies of the Software, and to permit persons to whom the Software is
 *  furnished to do so, subject to the following conditions:
 *
 *  The above copyright notice and this permission notice shall be included in all
 *  copies or substantial portions of the Software.
 *
 *  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 *  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 *  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 *  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 *  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 *  SOFTWARE.
 *
 **********************************************************************************/


#include "def.h"
#include "util.h"
#include "hex.h"


/*****************************************************************************************
 *
 *  H A N D L E R   P R O T O T Y P E S
 *
 *****************************************************************************************/


static int RTOOLETS_HEX_EncodeMain(char *tsArg[], unsigned int argCount);
static int RTOOLETS_HEX_DecodeMain(char *tsArg[], unsigned int argCount);

static void RTOOLETS_HEX_EncodeUsage(void);
static void RTOOLETS_HEX_DecodeUsage(void);


/*****************************************************************************************
 *
 *  L O C A L   V A R I A B L E S
 *
 *****************************************************************************************/


static const RTOOLETS_DEF lEncodeDef = {
	"HEX-ENCODE",
	"<input-file>",
	0,
	RTOOLETS_HEX_EncodeMain,
	RTOOLETS_HEX_EncodeUsage
};


static const RTOOLETS_DEF lDecodeDef = {
	"HEX-DECODE",
	NULL,
	0,
	RTOOLETS_HEX_DecodeMain,
	RTOOLETS_HEX_DecodeUsage
};


static RTOOLETS_NODE ltNode[] = {
	{ &lEncodeDef },
	{ &lDecodeDef }
};


/*****************************************************************************************
 *
 *  L O C A L   F U N C T I O N S
 *
 *****************************************************************************************/


/*****************************************************************************************
 *
 *  H A N D L E R   F U N C T I O N S
 *
 *****************************************************************************************/


static int RTOOLETS_HEX_EncodeMain(char *tsArg[], unsigned int argCount)
{
	return 0;  /*!! to do !!*/
}


static int RTOOLETS_HEX_DecodeMain(char *tsArg[], unsigned int argCount)
{
	return 0;  /*!! to do !!*/
}


static void RTOOLETS_HEX_EncodeUsage(void)
{
	/*!! to do !!*/
}


static void RTOOLETS_HEX_DecodeUsage(void)
{
	/*!! to do !!*/
}


/*****************************************************************************************
 *
 *  E X T E R N A L   F U N C T I O N S
 *
 *****************************************************************************************/


RTOOLETS_NODE* RTOOLETS_HEX_RegisterToolet(unsigned int index)
{
	return RTOOLETS_RegisterToolet(ltNode, RTOOLETS_TAB_COUNT(ltNode), index);
}
