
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
 *  Header File
 *
 *  Repository:    <http://source.retro-c.net/util.rtoolets.stdc>
 *  File:          /src/util.h//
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


#ifndef RTOOLETS_UTIL_H
#define RTOOLETS_UTIL_H


#include "def.h"


/*****************************************************************************************
 *
 *  M A C R O   D E F I N I T I O N S
 *
 *****************************************************************************************/


#define RTOOLETS_TAB_COUNT(X)             (sizeof (X) / sizeof *(X))


/*****************************************************************************************
 *
 *  F U N C T I O N   P R O T O T Y P E S
 *
 *****************************************************************************************/


RTOOLETS_NODE* RTOOLETS_RegisterToolet(RTOOLETS_NODE tNode[], unsigned int count, unsigned int index);

void RTOOLETS_ArgError(const RTOOLETS_DEF *pDef);
void RTOOLETS_Error(const char *sMsg, ...);
void RTOOLETS_Warning(const char *sMsg, ...);

void* RTOOLETS_MemAlloc(size_t size);
void RTOOLETS_MemFree(void *pPtr);

char RTOOLETS_HexEncode(unsigned char value);  /* value must be in the range 0x0..0xF */
unsigned char RTOOLETS_HexDecode(char c);      /* returns 0x10 if c is not a hexadecimal digit */

int RTOOLETS_IsStrEqual(const char *sStr1, const char *sStr2, int fIgnoreCase);

void RTOOLETS_PrintListItem(size_t *pPos, const char *sStr, int fFinal);


#endif  /* RTOOLETS_UTIL_H */
