// Console.h: interface for the CConsole class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CONSOLE_H__A7EC67B4_C04B_4162_98D5_BDEFD7FC6E16__INCLUDED_)
#define AFX_CONSOLE_H__A7EC67B4_C04B_4162_98D5_BDEFD7FC6E16__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "array.h"
#include "str.h"

class IConsole_Command
{
public:
	CStr			m_name;

public:
	IConsole_Command( const CStr& str );
	virtual ~IConsole_Command() {}
	
	virtual void Execute( const TArray<CStr>& args ) = 0;

	virtual const CStr& GetName() { return m_name; }
	virtual void GetInfo( CStr& str ) { str = ""; }
};

inline IConsole_Command::IConsole_Command( const CStr& str )
{
	m_name = str;
}

//-----------------------------------------------------------------

class CCmd_Quit : public IConsole_Command
{
public:
	CCmd_Quit() : IConsole_Command("quit") {}

	virtual void Execute( const TArray<CStr>& args );
};

//-----------------------------------------------------------------

class CCmd_Help : public IConsole_Command
{
public:
	CCmd_Help() : IConsole_Command("help") {}

	virtual void Execute( const TArray<CStr>& args );
};

//-----------------------------------------------------------------

class CCmd_ToggleConsole : public IConsole_Command
{
public:
	CCmd_ToggleConsole() : IConsole_Command("toggleconsole") {}

	virtual void Execute( const TArray<CStr>& args );
};

//-----------------------------------------------------------------

class CCmd_Save : public IConsole_Command
{
public:
	CCmd_Save() : IConsole_Command("save") {}

	virtual void Execute( const TArray<CStr>& args );
};

//-----------------------------------------------------------------

class CCmd_External : public IConsole_Command
{
public:
	typedef void (*CmdExecute)(const TArray<CStr>& args);

	CmdExecute m_pfnCmdExecute;

public:
	CCmd_External(const CStr& str, CmdExecute pfnCmdExecute) : IConsole_Command(str)
	{
		m_pfnCmdExecute = pfnCmdExecute;
	}

	virtual void Execute( const TArray<CStr>& args );
};

//-----------------------------------------------------------------

class CCmd_Variable : public IConsole_Command
{
public:
	CStr m_value;
public:
	CCmd_Variable(const CStr& str, const CStr& value) : IConsole_Command(str)
	{
		m_value = value;
	}

	virtual void Execute( const TArray<CStr>& args );
	virtual void GetInfo( CStr& str );

	const CStr& GetValue();

	int GetIntValue();
	float GetFloatValue();
	const char* GetStringValue();
};

//-----------------------------------------------------------------

class CConsole  
{
public:
	CConsole();
	~CConsole();

	void Init();

	void AddCommand( IConsole_Command* pCommand );
	void RemoveCommand( IConsole_Command* pCommand );

	void Execute(const char* text);

	void Output( const char* msg );

	void Render();

	void OnEvent(int key);

	void SetStatus(bool Status);
	void Toggle();
	bool IsToggled();

	void Help();

	void Save(const char* filename);

private:
	TArray<IConsole_Command*> m_Commands;
	TArray<CStr> m_history;
	CStr m_promt;
	int m_scroll;
	bool m_bToggle;
};

extern CConsole console;

void ConsoleOutputFunction( const char* msg );

#endif // !defined(AFX_CONSOLE_H__A7EC67B4_C04B_4162_98D5_BDEFD7FC6E16__INCLUDED_)
