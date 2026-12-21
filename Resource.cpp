// Resource.cpp: implementation of the CResource class.
//
//////////////////////////////////////////////////////////////////////

#include "debug.h"
#include "renderer.h"
#include "Resource.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CResource::CResource()
{
	m_pTexture = NULL;
	m_pVisual = NULL;
	m_pSound = NULL;
	m_resourceType = CResource::RESTYPE_NONE;
}

CResource::~CResource()
{
	m_pTexture = NULL;
	m_pVisual = NULL;
	m_pSound = NULL;
}

void CResource::Load( const char* filename, CResource::EResourceType resourceType )
{
	ASSERT(filename);
	m_filename = filename;

	m_resourceType = resourceType;

	switch (resourceType)
	{
	case CResource::RESTYPE_TEXTURE:
		m_pTexture = texcontainer->LoadTexture( filename );
		break;
	case CResource::RESTYPE_VISUAL:
		m_pVisual = CreateVisual(m_filename);
		break;
//	case CResource::RESTYPE_SOUND:
//		break;
	default:
		DError( "CResource::Load: unknown resource type %i\n", resourceType );
		break;
	}
}

CVisual* CResource::CreateVisual(const CStr& filename)
{
	CVisual* pVisual = NULL;

	if (strstr(filename.GetText(), ".jpg") || strstr(filename.GetText(), ".bmp") ||
		strstr(filename.GetText(), ".tga") || strstr(filename.GetText(), ".png"))
		pVisual = renderer->CreateVisual(VISUAL_SPRITE);

	if (strstr(filename.GetText(), ".msh"))
		pVisual = renderer->CreateVisual(VISUAL_MODEL);

	ASSERT(pVisual && "Unknown visual type required");

	pVisual->Load(filename.GetText());

	return pVisual;
}

/***********************************************/

static CResourceManager s_resourceManager;
CResourceManager* g_pResourceManager = &s_resourceManager;

CResourceManager::CResourceManager()
{
}

CResourceManager::~CResourceManager()
{
}

void CResourceManager::Init()
{
}

void CResourceManager::Shutdown()
{
}

void CResourceManager::Dump()
{
	int i;

	DPrintf("--- dump textures ---\n");
	for (i = 0; i < m_resources[CResource::RESTYPE_TEXTURE].GetSize(); i++)
	{
		DPrintf("%d: %s\n", i, m_resources[CResource::RESTYPE_TEXTURE][i]->m_filename.GetText());
	}

	DPrintf("--- dump visuals ---\n");
	for (i = 0; i < m_resources[CResource::RESTYPE_VISUAL].GetSize(); i++)
	{
		DPrintf("%d: %s\n", i, m_resources[CResource::RESTYPE_VISUAL][i]->m_filename.GetText());
	}

	DPrintf("--- dump sounds ---\n");
	for (i = 0; i < m_resources[CResource::RESTYPE_SOUND].GetSize(); i++)
	{
		DPrintf("%d: %s\n", i, m_resources[CResource::RESTYPE_SOUND][i]->m_filename.GetText());
	}
}

CResource* CResourceManager::LoadResource(const char* filename, CResource::EResourceType type)
{
	ASSERT(type>= CResource::RESTYPE_NONE||type<= CResource::RESTYPE_MAX);

	for (int i = 0; i < m_resources[type].GetSize(); i++)
	{
		if(m_resources[type][i]->m_filename==filename)
			return m_resources[type][i];
	}

	CResource* pResource = new CResource();
	pResource->Load(filename, type);
	m_resources[type].Add(pResource);
	return pResource;
}

CVisual* CResourceManager::LoadVisual(const char* filename)
{
	CResource* pResource = LoadResource(filename, CResource::RESTYPE_VISUAL);
	if(pResource)
		return pResource->m_pVisual;

	return NULL;
}

/***********************************************/