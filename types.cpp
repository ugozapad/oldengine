#include "types.h"

#include <stdio.h>

#include <Windows.h>

void myassert(const char* _Message, const char* _File, unsigned _Line)
{
	char szMessage[1024];
	sprintf(szMessage, "Assertion Failed: %s (File %s, Line %u)\n", _Message, _File, _Line);
	OutputDebugString(szMessage);

	__asm {int 3}
}
