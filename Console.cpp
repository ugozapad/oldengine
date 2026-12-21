// Console.cpp: implementation of the CConsole class.
//
//////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include "debug.h"
#include "renderer.h"
#include "fontmanager.h"
#include "Console.h"
#include "input.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>


char * ConsoleStrTok( char *strToken );

CConsole console;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CConsole::CConsole()
{
	m_promt = "";
	m_bToggle = false;
}

CConsole::~CConsole()
{

}

void CConsole::Init()
{
	static CCmd_Quit cmd_quit;
	AddCommand(&cmd_quit);
}

void CConsole::AddCommand(IConsole_Command* pCommand)
{
	ASSERT(pCommand);

	for( int i = 0; i < m_Commands.GetSize(); i++ )
	{
		if( m_Commands[i]->m_name == pCommand->m_name )
		{
			DPrintf("CConsole::AddCommand: already registered command %s\n", pCommand->m_name.GetText());
			return;
		}
	}

	m_Commands.Add(pCommand);
}

void CConsole::RemoveCommand(IConsole_Command* pCommand)
{
	if(m_Commands.Contains(pCommand))
	{
		int idx = m_Commands.IndexOf(pCommand);
		m_Commands.RemoveAt(idx);
	}
}

void CConsole::Execute(const char* text)
{
	static char buffer[10240];

	strcpy(buffer,text);

	char *commandName = ConsoleStrTok( buffer );

	char *commandArg = ConsoleStrTok( NULL );

	TArray<CStr> arguments;
    
	int numArgs = 0;

    while ( commandArg != NULL ) {
        ++numArgs;
		arguments.Add(CStr(commandArg));
        // ...do your per-argument processing, type checking etc.
        // Get the next argument token
        commandArg = ConsoleStrTok( NULL );

    }

	for( int i = 0; i < m_Commands.GetSize(); i++ )
	{
		if( m_Commands[i]->m_name == commandName )
		{
			m_Commands[i]->Execute(arguments);
			return;
		}
	}

	DPrintf("unknown command %s", commandName);
}

void CConsole::Render()
{
	if(!m_bToggle)
		return;

	OnEvent();

	renderer->DrawTextureColored(NULL, 0.0f, 0.0f, renderer->GetViewport().width, renderer->GetViewport().height * 0.5f, COLOR_RGBA(32,32,32,255));

	CFont *pFont = fontman.sysfont;
	float step = 0.0f;

	for( int i = 0; i < m_history.GetSize(); i++ )
	{
		pFont->PrintColor(0.0f, step, m_history[i].GetText(), COLOR_RGBA(255, 255, 255, 255));
		step += 14.0f;
	}

	static char input[1024];
	sprintf(input, "> %s", m_promt.GetText()? m_promt.GetText():"");
	pFont->PrintColor(0.0f, (renderer->GetViewport().height * 0.5f)-15.f, input, COLOR_RGBA(128, 128, 255, 255));
}

void CConsole::OnEvent()
{
	if (input->IsPressed(VK_RETURN) && !m_promt.IsEmpty())
	{
		Execute(m_promt.GetText());
		DPrintf("> %s", m_promt.GetText());
		m_promt.Clear();
	}
}

void CConsole::Output( const char* msg )
{
	m_history.Add(CStr(msg));
}

void ConsoleOutputFunction( const char* msg )
{
	console.Output(msg);
}

//-----------------------------------------------------------------

void CCmd_Quit::Execute( const TArray<CStr>& args )
{
	HWND hWnd = (HWND)renderer->Win32_GetWindow();
	PostMessage(hWnd, WM_QUIT, 0, 0);
}

//-----------------------------------------------------------------

void CCmd_External::Execute( const TArray<CStr>& args )
{
	ASSERT(m_pfnCmdExecute);
	m_pfnCmdExecute(args);
}

//-----------------------------------------------------------------

void CCmd_Variable::Execute( const TArray<CStr>& args )
{
	if(args.GetSize() > 0)
	{
		m_value = args[0];
	}
	else
	{
		DPrintf("%s %s", m_name.GetText(), m_value.GetText());
	}
}

const CStr& CCmd_Variable::GetValue()
{
	return m_value;
}

int CCmd_Variable::GetIntValue()
{
	return atoi(m_value.GetText());
}

float CCmd_Variable::GetFloatValue()
{
	return atof(m_value.GetText());
}

const char* CCmd_Variable::GetStringValue()
{
	return m_value.GetText();
}

//-----------------------------------------------------------------

char * ConsoleStrTok( char *strToken )
{
	// Where to start searching next
	static char *pNext;
	// Start of next token
	char *pStart;

	// If NULL is passed in, continue searching
	if ( strToken == NULL ) {
		if ( pNext != NULL ) {
			strToken = pNext;
		} else {
			// Reached end of original string
			return NULL;
		}
	}

	// Zero length string, so no more tokens to be found
	if ( *strToken == 0 ) {
		pNext = NULL;
		return NULL;
	}

	// Skip leading whitespace before next token
	while (	(*strToken == ' ') || (*strToken == '\t')
			|| (*strToken == '\n') ) {

		++strToken;
	}

	// It's a quoted literal - skip the first quote char
	if ( *strToken == '\"' ) {
		++strToken;

		pStart = strToken;

		// Find ending quote or end of string
		while ( (*strToken != '\"') && (*strToken != 0) ) {
			++strToken;
		}

		if ( *strToken == 0 ) {
			// Reached end of original string
			pNext = NULL;
		} else {
			// More to find, note where to continue searching
			*strToken = 0;
			pNext = strToken + 1;
		}

	} else {
		// Unquoted token
		pStart = strToken;

		// Find next whitespace delimiter or end of string
		while ( (*strToken != 0) && (*strToken != ' ') &&
				(*strToken != '\t') && (*strToken != '\n' ) ) {
			++strToken;
		}

		// Reached end of original string?
		if ( *strToken == 0 ) {
			pNext = NULL;
		} else {
			*strToken = 0;
			pNext = strToken + 1;
		}
		return pStart;
	}

	// Return ptr to start of token
	return pStart;
}

