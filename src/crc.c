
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
 *  File:          /src/crc.c//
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


#define _CRT_SECURE_NO_WARNINGS  /* be careful  */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "def.h"
#include "util.h"
#include "crc.h"


/*****************************************************************************************
 *
 *  M A C R O   D E F I N I T I O N S
 *
 *****************************************************************************************/


#define RTOOLETS_CRC_ALGO_DEFAULT         "CRC-32"

#define RTOOLETS_CRC_FLAG_REFLECT_INPUT   0x1  /* reverse input bytes */
#define RTOOLETS_CRC_FLAG_REFLECT_OUTPUT  0x2  /* reverse crc output */
#define RTOOLETS_CRC_FLAG_REFLECT         0x3  /* reverse input bytes and crc output */

#define RTOOLETS_CRC_BUF_SIZE             0x4000  /* 16 KB buffer */


/*****************************************************************************************
 *
 *  T Y P E   D E F I N I T I O N S
 *
 *****************************************************************************************/


#if defined (RTOOLETS_UINT64_AVAIL)
typedef RTOOLETS_UINT64 RTOOLETS_CRC_UINT;
#else
typedef RTOOLETS_UINT32 RTOOLETS_CRC_UINT;
#endif


typedef struct RTOOLETS_CRC_PARAMS {
	const char *sName;
	unsigned int len;
	unsigned int flags;
	RTOOLETS_CRC_UINT poly;
	RTOOLETS_CRC_UINT initValue;
	RTOOLETS_CRC_UINT invertMask;
} RTOOLETS_CRC_PARAMS;


typedef struct RTOOLETS_CRC_ALGO {
	struct RTOOLETS_CRC_ALGO *pNext;
	const RTOOLETS_CRC_PARAMS *pParams;
	RTOOLETS_CRC_UINT tCRC[256];
	RTOOLETS_CRC_UINT crc;
	RTOOLETS_CRC_UINT mask;
} RTOOLETS_CRC_ALGO;


/*****************************************************************************************
 *
 *  H A N D L E R   P R O T O T Y P E S
 *
 *****************************************************************************************/


static int RTOOLETS_CRC_Main(char *tsArg[], unsigned int argCount);
static void RTOOLETS_CRC_Usage(void);


/*****************************************************************************************
 *
 *  L O C A L   V A R I A B L E S
 *
 *****************************************************************************************/


static const RTOOLETS_CRC_PARAMS ltParams[] = {
#if defined (RTOOLETS_UINT64_AVAIL)
	{ "CRC-64-XZ", 64, RTOOLETS_CRC_FLAG_REFLECT, 0x42F0E1EBA9EA3693, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF },
	{ "CRC-64-ISO", 64, RTOOLETS_CRC_FLAG_REFLECT, 0x000000000000001B, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF },
	{ "CRC-64-ECMA", 64, 0, 0x42F0E1EBA9EA3693, 0x0000000000000000, 0x0000000000000000 },
#endif
	{ "CRC-32-CDROM", 32, RTOOLETS_CRC_FLAG_REFLECT, 0x8001801B, 0x00000000, 0x00000000 },
	{ "CRC-32-BZIP2", 32, 0, 0x04C11DB7, 0xFFFFFFFF, 0xFFFFFFFF },
	{ "CRC-32", 32, RTOOLETS_CRC_FLAG_REFLECT, 0x04C11DB7, 0xFFFFFFFF, 0xFFFFFFFF },
	{ "CRC-16-XMODEM", 16, 0, 0x1021, 0x0000, 0x0000 },
	{ "CRC-16-USB", 16, RTOOLETS_CRC_FLAG_REFLECT, 0x8005, 0xFFFF, 0xFFFF },
	{ "CRC-16-UMTS", 16, 0, 0x8005, 0x0000, 0x0000 },
	{ "CRC-16-KERMIT", 16, RTOOLETS_CRC_FLAG_REFLECT, 0x1021, 0x0000, 0x0000 },
	{ "CRC-16-IBM-SDLC", 16, RTOOLETS_CRC_FLAG_REFLECT, 0x1021, 0xFFFF, 0xFFFF },
	{ "CRC-16-IBM-3740", 16, 0, 0x1021, 0xFFFF, 0x0000 },
	{ "CRC-16", 16, RTOOLETS_CRC_FLAG_REFLECT, 0x8005, 0x0000, 0x0000 }
};


static const RTOOLETS_DEF lDef = {
	"CRC",
	"[ <input-file> ]*",
	1,
	RTOOLETS_CRC_Main,
	RTOOLETS_CRC_Usage
};


static RTOOLETS_NODE ltNode[] = {
	{ &lDef }
};


/*****************************************************************************************
 *
 *  L O C A L   F U N C T I O N S
 *
 *****************************************************************************************/


static void L_FileError(const char *sMsg, const char *sPath)
{
	assert(sMsg != NULL);
	assert(sPath != NULL);
	
	RTOOLETS_Error("%s file \"%s\"", sMsg, sPath);
}


static size_t L_LookupParams(const char *sName)
{
	size_t index;
	
	index = RTOOLETS_TAB_COUNT(ltParams);
	
	while (index > 0)
	{
		if (RTOOLETS_IsStrEqual(ltParams[--index].sName, sName, 1))
		{
			return index;
		}
	}
	
	return RTOOLETS_TAB_COUNT(ltParams);
}


static int L_IsRegisteredIndex(size_t tIndex[RTOOLETS_TAB_COUNT(ltParams)], size_t count, size_t index)
{
	while (count > 0)
	{
		if (tIndex[--count] == index)
		{
			return 1;  /* index has been registered already */
		}
	}
	
	return 0;
}


static void L_PrintValue(unsigned int len, RTOOLETS_CRC_UINT value)
{
	char sBuf[sizeof (RTOOLETS_CRC_UINT) * 2 + 1];
	size_t pos;
	
	assert((len > 0) && (len <= sizeof (RTOOLETS_CRC_UINT) * 8));
	
	pos = sizeof (RTOOLETS_CRC_UINT) * 2;
	
	sBuf[pos] = '\0';
	
	do
	{
		sBuf[--pos] = RTOOLETS_HexEncode((unsigned char)(value & 0xF));
		
		value >>= 4;
		
		len = (len > 4) ? len - 4 : 0;
	}
	while (len);
	
	printf("%s", &sBuf[pos]);
}


static int L_DecodeLen(unsigned int *pLen, const char *sStr)
{
	unsigned int len;
	unsigned int lenMax;
	
	assert(pLen != NULL);
	assert(sStr != NULL);
	
	if (*sStr != '\0')
	{
		lenMax = sizeof (RTOOLETS_CRC_UINT) * 8;
		len = 0;
		
		while (len <= lenMax)
		{
			if (*sStr == '\0')
			{
				if (len > 0)
				{
					*pLen = len;
					return 1;
				}
			}
			
			if ((*sStr >= '0') && (*sStr <= '9'))
			{
				len = (len * 10) + (*sStr++ - '0');
			}
			else
			{
				len = lenMax + 1;  /* exit the loop and fail */
				
			}
		}
	}
	
	RTOOLETS_Error("Invalid length in argument");
	
	return 0;
}


static int L_DecodeHex(RTOOLETS_CRC_UINT *pValue, const char *sStr)
{
	RTOOLETS_CRC_UINT value;
	size_t countMax;
	unsigned char digit;
	
	assert(pValue != NULL);
	assert(sStr != NULL);
	
	if (*sStr != '\0')
	{
		countMax = sizeof (RTOOLETS_CRC_UINT) * 2;
		value = 0;
		
		do
		{
			digit = RTOOLETS_HexDecode(*sStr++);
			
			if (digit > 0xF)
			{
				countMax = 1;  /* exit the loop and fail */
			}
			else
			{
				value = (value << 4) | digit;
				
				if (*sStr == '\0')
				{
					*pValue = value;
					return 1;
				}
			}
		}
		while (--countMax);
	}
	
	RTOOLETS_Error("Invalid hexadecimal value in argument");
	
	return 0;
}


static RTOOLETS_CRC_UINT L_ReverseValue(unsigned int len, RTOOLETS_CRC_UINT value)
{
	RTOOLETS_CRC_UINT result, mask;
	
	assert((len > 0) && (len <= sizeof (RTOOLETS_CRC_UINT) * 8));
	
	result = 0;
	mask = 1;
	
	do
	{
		result <<= 1;
		
		if (value & mask)
		{
			result |= 1;
		}
		
		mask <<= 1;
	}
	while (--len);
	
	return result;
}


static RTOOLETS_CRC_ALGO* L_CreateAlgo(const RTOOLETS_CRC_PARAMS *pParams)
{
	RTOOLETS_CRC_ALGO *pAlgo;
	RTOOLETS_CRC_UINT poly, mask, crc, data;
	unsigned int i, j;
	
	assert(pParams != NULL);
	assert((pParams->len >= 8) && (pParams->len <= sizeof (RTOOLETS_CRC_UINT) * 8));
	
	pAlgo = RTOOLETS_MemAlloc(sizeof (RTOOLETS_CRC_ALGO));
	
	if (pAlgo == NULL)
	{
		return NULL;
	}
	
	mask = (RTOOLETS_CRC_UINT)1 << (pParams->len - 1);
	
	pAlgo->pNext = NULL;
	pAlgo->pParams = pParams;
	pAlgo->tCRC[0] = 0;
	pAlgo->mask = (mask << 1) - 1;
	
	if (pParams->poly > pAlgo->mask)
	{
		RTOOLETS_Warning("Polynom exceeds CRC length (truncated)");
	}
	
	if (pParams->initValue > pAlgo->mask)
	{
		RTOOLETS_Warning("Initial value exceeds CRC length (truncated)");
	}
	
	if (pParams->invertMask > pAlgo->mask)
	{
		RTOOLETS_Warning("Invert mask exceeds CRC length (truncated)");
	}
	
	if (pParams->flags & RTOOLETS_CRC_FLAG_REFLECT_INPUT)
	{
		poly = L_ReverseValue(pParams->len, pParams->poly & pAlgo->mask);
		
		for (i = 1; i < 256; i++)
		{
			crc = 0;
			data = (RTOOLETS_CRC_UINT)i;
			
			for (j = 0; j < 8; j++)
			{
				if ((crc ^ data) & 1)
				{
					crc = (crc >> 1) ^ poly;
				}
				else
				{
					crc >>= 1;
				}
				
				data >>= 1;
			}
			
			pAlgo->tCRC[i] = crc;
		}
	}
	else
	{
		poly = pParams->poly & pAlgo->mask;
		
		for (i = 1; i < 256; i++)
		{
			crc = 0;
			data = (RTOOLETS_CRC_UINT)i << (pParams->len - 8);
			
			for (j = 0; j < 8; j++)
			{
				if ((crc ^ data) & mask)
				{
					crc = (crc << 1) ^ poly;
				}
				else
				{
					crc <<= 1;
				}
				
				data <<= 1;
			}
			
			pAlgo->tCRC[i] = crc & pAlgo->mask;
		}
	}
	
	return pAlgo;
}


static void L_ClearAlgoList(RTOOLETS_CRC_ALGO *pList)
{
	RTOOLETS_CRC_ALGO *pAlgo;
	
	while (pList != NULL)
	{
		pAlgo = pList;
		pList = pAlgo->pNext;
		
		RTOOLETS_MemFree(pAlgo);
	}
}


static int L_Run(RTOOLETS_CRC_ALGO *pList, const char *sPath, unsigned char *pBuf)
{
	RTOOLETS_CRC_ALGO *pAlgo;
	FILE *pFile;
	size_t index;
	size_t count;
	
	assert(pList != NULL);
	assert(sPath != NULL);
	
	/* open input file: */
	
	pFile = fopen(sPath, "rb");
	
	if (pFile == NULL)
	{
		L_FileError("Cannot open", sPath);
		return 0;
	}
	
	/* reset CRC values: */
	
	for (pAlgo = pList; pAlgo != NULL; pAlgo = pAlgo->pNext)
	{
		if (pAlgo->pParams->flags & RTOOLETS_CRC_FLAG_REFLECT_INPUT)
		{
			pAlgo->crc = L_ReverseValue(pAlgo->pParams->len, pAlgo->pParams->initValue & pAlgo->mask);
		}
		else
		{
			pAlgo->crc = pAlgo->pParams->initValue & pAlgo->mask;
		}
	}
	
	/* process input file: */
	
	printf("\n[%s]\n", sPath);
	
	do
	{
		count = fread(pBuf, 1, RTOOLETS_CRC_BUF_SIZE, pFile);
		
		if (ferror(pFile))
		{
			L_FileError("Failed reading from", sPath);
			fclose(pFile);
			return 0;
		}
		
		for (pAlgo = pList; pAlgo != NULL; pAlgo = pAlgo->pNext)
		{
			if (pAlgo->pParams->flags & RTOOLETS_CRC_FLAG_REFLECT_INPUT)
			{
				for (index = 0; index < count; ++index)
				{
					pAlgo->crc = (pAlgo->crc >> 8) ^ pAlgo->tCRC[(int)((pAlgo->crc & 0xFF) ^ pBuf[index])];
				}
			}
			else
			{
				for (index = 0; index < count; ++index)
				{
					pAlgo->crc = ((pAlgo->crc << 8) & pAlgo->mask) ^ pAlgo->tCRC[(int)((pAlgo->crc >> (pAlgo->pParams->len - 8)) ^ pBuf[index])];
				}
			}
		}
	}
	while (count >= RTOOLETS_CRC_BUF_SIZE);
	
	/* close input file: */
	
	if (fclose(pFile))
	{
		L_FileError("Failed closing", sPath);
		return 0;
	}
	
	/* output CRC value(s): */
	
	for (pAlgo = pList; pAlgo != NULL; pAlgo = pAlgo->pNext)
	{
		pAlgo->crc ^= pAlgo->pParams->invertMask & pAlgo->mask;
		
		/* initialize variables: */
		
		if (((pAlgo->pParams->flags & RTOOLETS_CRC_FLAG_REFLECT_INPUT) ? 1 : 0) != ((pAlgo->pParams->flags & RTOOLETS_CRC_FLAG_REFLECT_OUTPUT) ? 1 : 0))
		{
			pAlgo->crc = L_ReverseValue(pAlgo->pParams->len, pAlgo->crc);
		}
		
		printf("%s: ", pAlgo->pParams->sName);
		L_PrintValue(pAlgo->pParams->len, pAlgo->crc);
		printf("\n");
	}
	
	return 1;
}


/*****************************************************************************************
 *
 *  H A N D L E R   F U N C T I O N S
 *
 *****************************************************************************************/


static int RTOOLETS_CRC_Main(char *tsArg[], unsigned int argCount)
{
	size_t tIndex[RTOOLETS_TAB_COUNT(ltParams)];
	RTOOLETS_CRC_PARAMS params;
	const char *sArg;
	unsigned char *pBuf;
	RTOOLETS_CRC_ALGO *pList;
	RTOOLETS_CRC_ALGO *pAlgo;
	size_t index;
	size_t count;
	unsigned int argIndex;
	int fInfo;
	int fCustom;
	int fNoOpt;
	int fResult;
	
	/* initialize variables: */
	
	count = 0;
	fInfo = 0;
	fCustom = 0;
	fNoOpt = 0;
	argIndex = 0;
	
	params.sName = "CUSTOM";
	params.len = 0;
	params.flags = 0;
	params.poly = 0;
	params.initValue = 0;
	params.invertMask = 0;
	
	/* parse options: */
	
	while ((argIndex < argCount) && !fNoOpt)
	{
		sArg = tsArg[argIndex];
		
		if (sArg[0] != RTOOLETS_OPTION_PREFIX)
		{
			fNoOpt = 1;
		}
		else
		{
			if ((sArg[1] == RTOOLETS_OPTION_PREFIX) && (sArg[2] == '\0'))
			{
				fNoOpt = 1;
			}
			else if (RTOOLETS_IsStrEqual(&sArg[1], "ALL", 1))
			{
				/* register all (remaining) built-in CRC algorithms: */
				
				index = RTOOLETS_TAB_COUNT(ltParams);
				
				while (index > 0)
				{
					if (!L_IsRegisteredIndex(tIndex, count, --index))
					{
						tIndex[count++] = index;  /* register index */
					}
				}
			}
			else if (RTOOLETS_IsStrEqual(&sArg[1], "CUSTOM", 1))
			{
				if (++argIndex >= argCount)
				{
					RTOOLETS_ArgError(&lDef);
					return 0;
				}
				
				if (!L_DecodeLen(&params.len, tsArg[argIndex]))
				{
					return 0;
				}
				
				fCustom = 1;
			}
			else if (RTOOLETS_IsStrEqual(&sArg[1], "POLY", 1))
			{
				if (++argIndex >= argCount)
				{
					RTOOLETS_ArgError(&lDef);
					return 0;
				}
				
				if (!L_DecodeHex(&params.poly, tsArg[argIndex]))
				{
					return 0;
				}
				
				fCustom = 1;
			}
			else if (RTOOLETS_IsStrEqual(&sArg[1], "INIT", 1))
			{
				if (++argIndex >= argCount)
				{
					RTOOLETS_ArgError(&lDef);
					return 0;
				}
				
				if (!L_DecodeHex(&params.initValue, tsArg[argIndex]))
				{
					return 0;
				}
				
				fCustom = 1;
			}
			else if (RTOOLETS_IsStrEqual(&sArg[1], "MASK", 1))
			{
				if (++argIndex >= argCount)
				{
					RTOOLETS_ArgError(&lDef);
					return 0;
				}
				
				if (!L_DecodeHex(&params.invertMask, tsArg[argIndex]))
				{
					return 0;
				}
				
				fCustom = 1;
			}
			else if (RTOOLETS_IsStrEqual(&sArg[1], "REFIN", 1))
			{
				params.flags |= RTOOLETS_CRC_FLAG_REFLECT_INPUT;
				fCustom = 1;
			}
			else if (RTOOLETS_IsStrEqual(&sArg[1], "REFOUT", 1))
			{
				params.flags |= RTOOLETS_CRC_FLAG_REFLECT_OUTPUT;
				fCustom = 1;
			}
			else if (RTOOLETS_IsStrEqual(&sArg[1], "REFLECT", 1))
			{
				params.flags |= RTOOLETS_CRC_FLAG_REFLECT;
				fCustom = 1;
			}
			else if (RTOOLETS_IsStrEqual(&sArg[1], "INFO", 1))
			{
				fInfo = 1;
			}
			else
			{
				/* register specified built-in CRC algorithm: */
				
				index = L_LookupParams(&sArg[1]);
			
				if (index >= RTOOLETS_TAB_COUNT(ltParams))
				{
					RTOOLETS_ArgError(&lDef);
					return 0;
				}
				
				if (!L_IsRegisteredIndex(tIndex, count, index))
				{
					tIndex[count++] = index;  /* register index */
				}
			}
			
			++argIndex;
		}
	}
	
	/* validate custom CRC algorithm arguments: */
	
	if (fCustom && !params.len)
	{
		RTOOLETS_Warning("Custom CRC algorithm option(s) ignored due to missing -CUSTOM option");
	}
	
	/* show built-in CRC capabilities if requested: */
	
	if (fInfo)
	{
		printf("\nBuilt-in CRC capabilities:\n\n");
		
		index = RTOOLETS_TAB_COUNT(ltParams);
		
		do
		{
			--index;
			
			printf("%s: len=%d", ltParams[index].sName, (int)ltParams[index].len);
			printf(", poly=");
			L_PrintValue(ltParams[index].len, ltParams[index].poly);
			printf(", initValue=");
			L_PrintValue(ltParams[index].len, ltParams[index].initValue);
			printf(", invertMask=");
			L_PrintValue(ltParams[index].len, ltParams[index].invertMask);
			
			switch (ltParams[index].flags & RTOOLETS_CRC_FLAG_REFLECT)
			{
			case RTOOLETS_CRC_FLAG_REFLECT_INPUT:
				
				printf(", reverse input");
				break;
				
			case RTOOLETS_CRC_FLAG_REFLECT_OUTPUT:
				
				printf(", reverse output");
				break;
				
			case RTOOLETS_CRC_FLAG_REFLECT:
				
				printf(", reverse input and output");
				break;
			}
			
			printf("\n");
		}
		while (index);
		
		printf("\nMaximum supported CRC length is %d bits\n", (int)(sizeof (RTOOLETS_CRC_UINT) * 8));
	}
	
	/* calculate CRCs of specified input files: */
	
	fResult = 1;
	
	if (argIndex < argCount)
	{
		pList = NULL;
		
		/* create custom algorithm if specified: */
		
		if (params.len)
		{
			pList = L_CreateAlgo(&params);
			
			if (pList == NULL)
			{
				L_ClearAlgoList(pList);
				return 0;
			}
		}
		
		/* create built-in algorithms from tIndex[]: */
		
		while (count > 0)
		{
			pAlgo = L_CreateAlgo(&ltParams[tIndex[--count]]);
			
			if (pAlgo == NULL)
			{
				L_ClearAlgoList(pList);
				return 0;
			}
			
			pAlgo->pNext = pList;
			pList = pAlgo;
		}
		
		if (pList == NULL)
		{
			/* default algorithm: */
			
			index = L_LookupParams(RTOOLETS_CRC_ALGO_DEFAULT);
			
			if (index >= RTOOLETS_TAB_COUNT(ltParams))
			{
				RTOOLETS_Error("Default CRC algorithm not found");
			}
			
			pList = L_CreateAlgo(&ltParams[index]);
			
			if (pList == NULL)
			{
				L_ClearAlgoList(pList);
				return 0;
			}
		}
		
		pBuf = RTOOLETS_MemAlloc(RTOOLETS_CRC_BUF_SIZE);
		
		if (pBuf != NULL)
		{
			/* process input files (continue on error but return 0): */
			
			do
			{
				if (!L_Run(pList, tsArg[argIndex], pBuf))
				{
					fResult = 0;
				}
			}
			while (++argIndex < argCount);
			
			RTOOLETS_MemFree(pBuf);
		}
		
		L_ClearAlgoList(pList);
	}
	else if (!fInfo)
	{
		RTOOLETS_Warning("No input file");
	}
	
	return fResult;
}


static void RTOOLETS_CRC_Usage(void)
{
	size_t index;
	size_t pos;
	
	printf("\nOptions:\n\n");
	printf("  %c<algorithm>   Select built-in CRC algorithm\n", RTOOLETS_OPTION_PREFIX);
	printf("  %cALL           Select all built-in CRC algorithms\n", RTOOLETS_OPTION_PREFIX);
	printf("  %cCUSTOM <len>  Select custom CRC algorithm of length <len> (dec value)\n", RTOOLETS_OPTION_PREFIX);
	printf("  %cPOLY <value>  Set polynom of custom CRC algorithm (hex value)\n", RTOOLETS_OPTION_PREFIX);
	printf("  %cINIT <value>  Set initial value of custom CRC algorithm (hex value)\n", RTOOLETS_OPTION_PREFIX);
	printf("  %cMASK <value>  Set invert mask of custom CRC algorithm (hex value)\n", RTOOLETS_OPTION_PREFIX);
	printf("  %cREFIN         Reflect (reverse) input bytes of custom CRC algorithm\n", RTOOLETS_OPTION_PREFIX);
	printf("  %cREFOUT        Reflect (reverse) CRC output of custom CRC algorithm\n", RTOOLETS_OPTION_PREFIX);
	printf("  %cREFLECT       Apply %cREFIN and %cREFOUT (reflected custom CRC algorithm)\n", RTOOLETS_OPTION_PREFIX, RTOOLETS_OPTION_PREFIX, RTOOLETS_OPTION_PREFIX);
	printf("  %cTRBV-64       Additionally output CRC in Retro-Frame TRBV-64 mode\n", RTOOLETS_OPTION_PREFIX);
	printf("  %cINFO          Output built-in CRC capabilities\n", RTOOLETS_OPTION_PREFIX);
	printf("\nArguments:\n\n");
	printf("  <input-file>   File of which the CRC checksum is to be calculated\n");
	
	printf("\nBuilt-in CRC algorithms:\n\n");
	
	index = RTOOLETS_TAB_COUNT(ltParams);
	pos = 0;
	
	while (--index)
	{
		RTOOLETS_PrintListItem(&pos, ltParams[index].sName, 0);
	}
	
	RTOOLETS_PrintListItem(&pos, ltParams[0].sName, 1);
}


/*****************************************************************************************
 *
 *  E X T E R N A L   F U N C T I O N S
 *
 *****************************************************************************************/


RTOOLETS_NODE* RTOOLETS_CRC_RegisterToolet(unsigned int index)
{
	return RTOOLETS_RegisterToolet(ltNode, RTOOLETS_TAB_COUNT(ltNode), index);
}
