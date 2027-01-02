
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
 *  File:          /src/main.c//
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
#include <stdio.h>
#include <stdlib.h>
#include "def.h"
#include "util.h"
#include "crc.h"
#include "hex.h"


/*****************************************************************************************
 *
 *  M A C R O   D E F I N I T I O N S
 *
 *****************************************************************************************/


#define RTOOLETS_COPYRIGHT                "Copyright (c) 2027 Ingo Boehmer <ingo@retro-leisure.net>"
#define RTOOLETS_VERSION                  "1.0!0 (dev)"


#if !defined (RTOOLETS_CRC) && !defined (RTOOLETS_HEX)

/* define all modules if no module has been defined for compile: */

#define RTOOLETS_CRC
#define RTOOLETS_HEX

#endif


/*****************************************************************************************
 *
 *  LOCAL FUNCTIONS
 *
 *****************************************************************************************/


static RTOOLETS_NODE** L_RegisterModule(RTOOLETS_NODE **ppList, RTOOLETS_NODE* RegisterToolet(unsigned int))
{
	unsigned int index;
	
	assert(RegisterToolet != NULL);
	
	index = 0;
	
	*ppList = RegisterToolet(0);
	
	while (*ppList != NULL)
	{
		ppList = &(*ppList)->pNext;
		
		*ppList = RegisterToolet(++index);
	}
	
	return ppList;
}


static const RTOOLETS_DEF* L_LookupDef(const char *sToolet, const RTOOLETS_NODE *pList)
{
	while (pList != NULL)
	{
		if (RTOOLETS_IsStrEqual(pList->pDef->sToolet, sToolet, 1))
		{
			return pList->pDef;  /* toolet found */
		}
		
		pList = pList->pNext;
	}
	
	return NULL;
}


static void L_TooletUsage(const RTOOLETS_DEF *pDef)
{
	assert(pDef != NULL);
	
	printf("  RTOOLETS %s", pDef->sToolet);
	
	if (pDef->sArgs != NULL)
	{
		if (pDef->fOptions)
		{
			printf(" [ <option> ]* [ %c%c ] %s\n", RTOOLETS_OPTION_PREFIX, RTOOLETS_OPTION_PREFIX, pDef->sArgs);
		}
		else
		{
			printf(" %s\n", pDef->sArgs);
		}
	}
	else
	{
		if (pDef->fOptions)
		{
			printf(" [ <option> ]*\n");
		}
		else
		{
			printf("\n");
		}
	}
}


static void L_ProgramUsage(const RTOOLETS_NODE *pList)
{
	RTOOLETS_DEF def;
	
	printf("\nUsage:\n\n");
	
	while (pList != NULL)
	{
		L_TooletUsage(pList->pDef);
		pList = pList->pNext;
	}
	
	def.sToolet = "LICENSE";
	def.sArgs = NULL;
	def.fOptions = 0;
	
	L_TooletUsage(&def);
	
	printf("\nRun RTOOLETS <toolet> without further arguments for toolet argument usage.\n");
}


static void L_ListToolets(const RTOOLETS_NODE *pList)
{
	size_t pos;
	
	if (pList != NULL)
	{
		printf("\nAvailable toolets:\n\n");
		
		pos = 0;
		
		while (pList->pNext != NULL)
		{
			RTOOLETS_PrintListItem(&pos, pList->pDef->sToolet, 0);
			pList = pList->pNext;
		}
		
		RTOOLETS_PrintListItem(&pos, pList->pDef->sToolet, 1);
	}
	
	printf("\nRun RTOOLETS without any argument for general usage.\n");
}


/*****************************************************************************************
 *
 *  P R O G R A M   E N T R Y   P O I N T
 *
 *****************************************************************************************/


int main(int argc, char *argv[])
{
	const RTOOLETS_DEF *pDef;
	RTOOLETS_NODE *pList;
	RTOOLETS_NODE **ppList;
	int fLicense;
	int exitCode;
	
	pList = NULL;
	ppList = &pList;
	
	/* register all modules here: */
	
#if defined (RTOOLETS_CRC)
	ppList = L_RegisterModule(ppList, RTOOLETS_CRC_RegisterToolet);
#endif

#if defined (RTOOLETS_HEX)
	ppList = L_RegisterModule(ppList, RTOOLETS_HEX_RegisterToolet);
#endif
	
	/* evaluate first argument (if given): */
	
	pDef = NULL;
	fLicense = 0;
	
	if (argc > 1)
	{
		if (RTOOLETS_IsStrEqual(argv[1], "LICENSE", 1))
		{
			fLicense = 1;
		}
		else
		{
			pDef = L_LookupDef(argv[1], pList);
		}
	}
	
	/* show license, show usage or call toolet (depending on first argument): */
	
	exitCode = EXIT_SUCCESS;
	
	fprintf(stderr, "RTOOLETS - Retro Mini-Tools Collection v%s\n", RTOOLETS_VERSION);
	
	if (fLicense)
	{
		printf("\nMIT License\n\n%s\n\n", RTOOLETS_COPYRIGHT);
		printf("Permission is hereby granted, free of charge, to any person obtaining a copy\n");
		printf("of this software and associated documentation files (the \"Software\"), to deal\n");
		printf("in the Software without restriction, including without limitation the rights\n");
		printf("to use, copy, modify, merge, publish, distribute, sublicense, and/or sell\n");
		printf("copies of the Software, and to permit persons to whom the Software is\n");
		printf("furnished to do so, subject to the following conditions:\n\n");
		printf("The above copyright notice and this permission notice shall be included in all\n");
		printf("copies or substantial portions of the Software.\n\n");
		printf("THE SOFTWARE IS PROVIDED \"AS IS\", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR\n");
		printf("IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,\n");
		printf("FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE\n");
		printf("AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER\n");
		printf("LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,\n");
		printf("OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE\n");
		printf("SOFTWARE.\n\n");
		printf("Source: <http://source.retro-c.net/util.rtoolets.stdc>\n");
	}
	else
	{
		fprintf(stderr, "%s\n", RTOOLETS_COPYRIGHT);
		
		if (pDef == NULL)
		{
			/* no toolet specified or found: */
			
			if (argc <= 1)
			{
				L_ProgramUsage(pList);
			}
			else
			{
				RTOOLETS_Error("Toolet \"%s\" is not available", argv[1]);
				L_ListToolets(pList);
				exitCode = EXIT_FAILURE;
			}
		}
		else if ((pDef->sArgs == NULL) && !pDef->fOptions)
		{
			/* toolet without arguments: */
			
			if (argc > 2)
			{
				RTOOLETS_ArgError(pDef);
				exitCode = EXIT_FAILURE;
			}
			else if (!pDef->MainFunc(NULL, 0))
			{
				exitCode = EXIT_FAILURE;
			}
		}
		else if (argc <= 2)
		{
			/* show usage of toolet with arguments: */
			
			printf("\nUsage:\n\n");
			
			L_TooletUsage(pDef);
			
			if (pDef->UsageFunc != NULL)
			{
				pDef->UsageFunc();
			}
		}
		else if (!pDef->MainFunc(&argv[2], (unsigned int)(argc - 2)))
		{
			exitCode = EXIT_FAILURE;
		}
	}
	
	return exitCode;
}
