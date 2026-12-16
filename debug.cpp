#include <Windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "types.h"
#include "debug.h"
//#include <DbgHelp.h>

//#pragma comment(lib, "dbghelp.lib")

FILE* g_logFile = 0;

pfnDebugOutputFunction g_pfnDebugOutputFunction = NULL;

void Debug_SetAdditionalOutput( pfnDebugOutputFunction pFunction )
{
	g_pfnDebugOutputFunction = pFunction;
}

#define LOG_FLUSH

//-----------------------------------------------------------------------------
// Name: MyUnhandledExceptionFilter()
// Desc: 
//-----------------------------------------------------------------------------
#if 0
LONG WINAPI MyUnhandledExceptionFilter(EXCEPTION_POINTERS* pExceptionPointers) {
    HANDLE hDumpFile = CreateFile("CrashDump.dmp", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

    if (hDumpFile != INVALID_HANDLE_VALUE) {
        MINIDUMP_EXCEPTION_INFORMATION dumpInfo;
        dumpInfo.ExceptionPointers = pExceptionPointers;
        dumpInfo.ThreadId = GetCurrentThreadId();
        dumpInfo.ClientPointers = TRUE;

        MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), hDumpFile, MiniDumpNormal, &dumpInfo, NULL, NULL);
        CloseHandle(hDumpFile);
    }

    return EXCEPTION_EXECUTE_HANDLER;
}
#endif

void Debug_Init()
{
	g_logFile = fopen( "game.log", "w" );
	ASSERT( g_logFile );

#if 0 
	SetUnhandledExceptionFilter( MyUnhandledExceptionFilter );
#endif

	DPrintf("Log started\n");
}

void Debug_Shutdown()
{
	fclose( g_logFile );
}

void DPrintf( const char* msg, ... )
{
	static char buffer[ 1024 ];
	va_list		args;

	va_start( args, msg );
	int len = vsprintf( buffer, msg, args );
	va_end( args );

	if (g_logFile)
		fwrite( buffer, len, 1, g_logFile );

	if (g_pfnDebugOutputFunction)
		g_pfnDebugOutputFunction( buffer );

#ifdef LOG_FLUSH
	if (g_logFile)
		fflush(g_logFile); 
#endif
}

void DError( const char* msg, ... )
{
	static char buffer[ 1024 ];
	va_list		args;

	va_start( args, msg );
	vsprintf( buffer, msg, args );
	va_end( args );

	// DPrintf error to log
	DPrintf( "%s\n", buffer );

	fflush( g_logFile );

	MessageBox( NULL, buffer, "Critical Error", MB_OK | MB_ICONERROR );

	ExitProcess( -1 );
}