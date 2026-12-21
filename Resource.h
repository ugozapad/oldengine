// Resource.h: interface for the CResource class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_RESOURCE_H__511A0151_C4E6_4E61_A0C9_F23BFB0B44B3__INCLUDED_)
#define AFX_RESOURCE_H__511A0151_C4E6_4E61_A0C9_F23BFB0B44B3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <stdio.h>
#include "array.h"
#include "str.h"

class CResource
{
public:
	enum EResourceType
	{
		RESTYPE_NONE,
		RESTYPE_TEXTURE,
		RESTYPE_VISUAL,
		RESTYPE_SOUND,

		RESTYPE_MAX
	};

public:
	union
	{
		class CTexture* m_pTexture;
		class CVisual* m_pVisual;
		class CSound* m_pSound;
	};

	EResourceType m_resourceType;

	CStr m_filename;

public:
	CResource();
	~CResource();

	void Load(const char* filename, CResource::EResourceType resourceType);

private:
	CVisual* CreateVisual(const CStr& filename);

};

/***********************************************/

class CResourceManager
{
private:
	TArray<CResource*> m_resources[CResource::RESTYPE_MAX];

public:
	CResourceManager();
	~CResourceManager();

	void Init();
	void Shutdown();

	void Dump();

	CResource* LoadResource(const char* filename, CResource::EResourceType type);

	CVisual* LoadVisual(const char* filename);
};

extern CResourceManager* g_pResourceManager;

#endif // !defined(AFX_RESOURCE_H__511A0151_C4E6_4E61_A0C9_F23BFB0B44B3__INCLUDED_)
