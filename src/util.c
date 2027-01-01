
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
 *  File:          /src/util.c//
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


#define _CRT_SECURE_NO_WARNINGS  /* be careful */

#include <assert.h>
#include <ctype.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include "def.h"
#include "util.h"


/*****************************************************************************************
 *
 *  E X T E R N A L   F U N C T I O N S
 *
 *****************************************************************************************/


RTOOLETS_NODE* RTOOLETS_RegisterToolet(RTOOLETS_NODE tNode[], unsigned int count, unsigned int index)
{
	if (index >= count)
	{
		return NULL;
	}
	
	tNode[index].pNext = NULL;
	
	return &tNode[index];
}


void RTOOLETS_ArgError(const RTOOLETS_DEF *pDef)
{
	assert(pDef != NULL);
	
	fprintf(stderr, "\nERROR: Invalid argument(s).\n\nYou may run RTOOLETS %s without any argument", pDef->sToolet);
	
	if ((pDef->sArgs != NULL) || pDef->fOptions)
	{
		fprintf(stderr, " to show usage.\n");
	}
	
	fprintf(stderr, ".\n");
}


void RTOOLETS_Error(const char *sMsg, ...)
{
	va_list args;
	
	assert(sMsg != NULL);
	
	va_start(args, sMsg);
	
	fprintf(stderr, "\nERROR: ");
	
	vfprintf(stderr, sMsg, args);
	
	fprintf(stderr, ".\n");
	
	va_end(args);
}


void RTOOLETS_Warning(const char *sMsg, ...)
{
	va_list args;
	
	assert(sMsg != NULL);
	
	va_start(args, sMsg);
	
	fprintf(stderr, "WARNING: ");
	
	vfprintf(stderr, sMsg, args);
	
	fprintf(stderr, ".\n");
	
	va_end(args);
}


void* RTOOLETS_MemAlloc(size_t size)
{
	void *pPtr;
	
	pPtr = malloc(size);
	
	if (pPtr == NULL)
	{
		RTOOLETS_Error("Out of memory");
	}
	
	return pPtr;
}


void RTOOLETS_MemFree(void *pPtr)
{
	if (pPtr != NULL)
	{
		free(pPtr);
	}
}


char RTOOLETS_HexEncode(unsigned char value)
{
	assert((value >= 0x0) && (value <= 0xF));
	
	return (char)(value + ((value >= 10) ? 'A' - 10 : '0'));
}


unsigned char RTOOLETS_HexDecode(char c)
{
	if ((c >= '0') && (c <= '9'))
	{
		return (unsigned char)(c - '0');
	}
	
	if ((c >= 'A') && (c <= 'F'))
	{
		return (unsigned char)(c - 'A' + 10);
	}
	
	if ((c >= 'a') && (c <= 'f'))
	{
		return (unsigned char)(c - 'a' + 10);
	}
	
	return 0x10;
}


int RTOOLETS_IsStrEqual(const char *sStr1, const char *sStr2, int fIgnoreCase)
{
	assert(sStr1 != NULL);
	assert(sStr2 != NULL);
	
	if (!fIgnoreCase)
	{
		while ((*sStr1 != '\0') || (*sStr2 != '\0'))
		{
			if (*sStr1++ != *sStr2++)
			{
				return 0;
			}
		}
	}
	else
	{
		while ((*sStr1 != '\0') || (*sStr2 != '\0'))
		{
			if (toupper(*sStr1++) != toupper(*sStr2++))
			{
				return 0;
			}
		}
	}
	
	return 1;
}


void RTOOLETS_PrintListItem(size_t *pPos, const char *sStr, int fFinal)
{
	size_t pos;
	size_t len;
	
	assert(pPos != NULL);
	assert(sStr != NULL);
	
	pos = *pPos;
	len = strlen(sStr) + 1;
	
	if (!fFinal)
	{
		++len;
	}
	
	if (!pos)
	{
		printf(" ");
		pos = 1;
	}
	else if (pos + len >= RTOOLETS_PRINT_WIDTH)
	{
		printf("\n ");
		pos = 1;
	}
	
	if (!fFinal)
	{
		printf(" %s,", sStr);
	}
	else
	{
		printf(" %s\n", sStr);
	}
	
	*pPos = pos + len;
}

