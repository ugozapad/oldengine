// Skeleton.h: interface for the CSkeleton class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SKELETON_H__4982FB9C_8D4D_40B8_88F0_3BE16FD140A4__INCLUDED_)
#define AFX_SKELETON_H__4982FB9C_8D4D_40B8_88F0_3BE16FD140A4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "renderer.h"

#define SKELETON_VERSION 1

struct SkeletonHeader
{
	byte version;
	uint vertexcount;
	uint indexcount;
	uint bonecount;
	char shadername[64];
};

struct VertSkeleton
{
	Vec3 pos;
	Vec3 normal;
	Vec2 texcoord;
};

struct VertSkeleton_BoneInfluence
{
	float weight;
	float boneid;
};

struct VertSkeleton_VBuf
{
	Vec3 pos;
	Vec3 normal;
	Vec2 texcoord;
	float weight;
	float boneid;
};

class CSkeleton;

class CBone
{
	friend class CSkeleton;
public:
	CBone();
	~CBone();

private:
	Matrix4x4 m_Matrix;
	Vec3 m_Position;
	Vec4 m_Rotation;
	int m_Parent;
};

inline CBone::CBone()
{
	m_Position = Vec3(0.0f, 0.0f, 0.0f);
	m_Rotation = Vec4(0.0f, 0.0f, 0.0f, 1.0f); // w 1.0 is quat identity
	m_Parent = -1;
}

inline CBone::~CBone()
{
}

/* Skeleton Visual */

class CSkeleton : public CVisual  
{
public:
	CSkeleton();
	virtual ~CSkeleton();
	
	virtual void Render(const SRenderData* rnd_data);
	virtual void Load(const char* filename);

	void GenerateVertexBuffer();
	void GenerateBindMatrices();

private:
	TArray<CBone*> m_Bones;
	TArray<VertSkeleton> m_Verts;
	TArray<VertSkeleton_BoneInfluence> m_BoneInfluence;
	TArray<Matrix4x4> m_BindMatrices;
	CSkeleton* m_pParent;
	CVertexBuffer* m_pVB;
	int m_Index;
};

#endif // !defined(AFX_SKELETON_H__4982FB9C_8D4D_40B8_88F0_3BE16FD140A4__INCLUDED_)
