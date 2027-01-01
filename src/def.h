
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
 *  File:          /src/def.h//
 *  Version:       01.00.00
 *  Environments:  C90 [ C99, MSC ]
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


#ifndef RTOOLETS_DEF_H
#define RTOOLETS_DEF_H


#include <stdlib.h>  /* make NULL and size_t available */


/*****************************************************************************************
 *
 *  M A C R O   D E F I N I T I O N S
 *
 *****************************************************************************************/


#if defined (RTOOLETS_OPTION_PREFIX_SLASH)
#define RTOOLETS_OPTION_PREFIX            '/'
#else
#define RTOOLETS_OPTION_PREFIX            '-'
#endif

#define RTOOLETS_PRINT_WIDTH              79

#define RTOOLETS_UINT64_AVAIL  /* may be undef'ed if 64 bit is not supported (see below) */


/*****************************************************************************************
 *
 *  T Y P E   D E F I N I T I O N S
 *
 *****************************************************************************************/


#if __STDC_VERSION__ >= 199901

/* C99-style fixed width integer types using stdint (preferred): */

#include <stdint.h>

typedef uint8_t RTOOLETS_UINT8;
typedef uint16_t RTOOLETS_UINT16;
typedef uint32_t RTOOLETS_UINT32;
typedef uint64_t RTOOLETS_UINT64;

#elif defined (_MSC_VER)

/* Microsoft-style fixed width integer types: */

typedef unsigned __int8 RTOOLETS_UINT8;
typedef unsigned __int16 RTOOLETS_UINT16;
typedef unsigned __int32 RTOOLETS_UINT32;
typedef unsigned __int64 RTOOLETS_UINT64;

#else

/* auto-detect fixed width integer types using limits: */

#include <limits.h>

typedef unsigned char RTOOLETS_UINT8;
typedef unsigned short RTOOLETS_UINT16;

#if UINT_MAX == 0xFFFFFFFF
typedef unsigned int RTOOLETS_UINT32;
#elif ULONG_MAX == 0xFFFFFFFF
typedef unsigned long RTOOLETS_UINT32;
#endif

#if (ULONG_MAX - 0xFFFFFFFF) / 0xFFFFFFFF > 0xFFFFFFFF
typedef unsigned long RTOOLETS_UINT64;
#elif defined (ULLONG_MAX)
typedef unsigned long long RTOOLETS_UINT64;
#else
#undef RTOOLETS_UINT64_AVAIL
#endif

#endif


typedef struct RTOOLETS_DEF {
	const char *sToolet;
	const char *sArgs;    /* may be NULL */
	int fOptions;
	int (*MainFunc)(char *tsArg[], unsigned int argCount);
	void (*UsageFunc)(void);
} RTOOLETS_DEF;


typedef struct RTOOLETS_NODE {
	const RTOOLETS_DEF *pDef;
	struct RTOOLETS_NODE *pNext;
} RTOOLETS_NODE;


#endif  /* RTOOLETS_DEF_H */
