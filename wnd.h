#ifndef CWND_H
#define CWND_H

#include "lemath.h"
#include "array.h"
#include "str.h"
#include "fontmanager.h"

enum EWndFlags
{
	WNDFLAG_TRANSPARENT = 1 << 1,
};

class CTexture;

class CWndBase
{
public:
	CWndBase(void);
	virtual ~CWndBase(void);

	virtual void Render();

	void SetPosition(float x, float y);
	void SetSize(float x, float y);
	void SetTexture(const char* filename);
	void SetText(const char* text);

	void AutoResize();
	void CalculateAnchorCenter();
	

	void AddChildren(CWndBase* pWnd);
	void RemoveChildren(CWndBase* pWnd);

public:
	static bool ms_bDrawDebug;

	TArray<CWndBase*> m_Children;
	CTexture* m_pTexture;
	CFont* m_pFont;
	CStr m_Text;
	Vec2 m_Position;
	Vec2 m_Size;
	uint m_Color;
};

extern CWndBase* g_pDesktop;

class CWndButton : public CWndBase
{
public:
	CWndButton();
	virtual ~CWndButton();

	virtual void Render();

private:
	uint m_HoveredColor;
};

class CWndDebugText : public CWndBase
{
public:
	CWndDebugText();
	~CWndDebugText();
	
	void AddText(const char* text);
	
	void Render();
private:	
	TArray<CStr> m_Strings;	
};

extern CWndDebugText debugText;



#endif
