// Skeleton.cpp: implementation of the CSkeleton class.
//
//////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include "debug.h"
#include "Skeleton.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSkeleton::CSkeleton()
{
	m_pVB = NULL;
	m_Index = -1;
}

CSkeleton::~CSkeleton()
{
	if( m_pVB )
	{
		delete m_pVB;
		m_pVB = NULL;
	}
}

void CSkeleton::Render(const SRenderData* rnd_data)
{
	// Skinning process
	VertSkeleton* pvVertices;
	//pVertexBuf->Lock( VERTEX_BUFFER_LOCK_WRITEONLY, (void**)&pvVertices );
	ASSERT( m_pVB->Lock( VERTEX_BUFFER_LOCK_WRITEONLY, (void**)&pvVertices ) );

	CBone* pBone;

	for( int i = 0; i < m_Verts.GetSize(); i++ )
	{
		ASSERT( m_Bones[ (int)m_BoneInfluence[ i ].boneid ] );

		pBone = m_Bones[ (int)m_BoneInfluence[ i ].boneid ];

		if( pBone->m_Parent != -1 )
			pvVertices->pos = ( m_BindMatrices[ i ] * m_Bones[ pBone->m_Parent ]->m_Matrix * pBone->m_Matrix ) * m_Verts[ i ].pos;
		else
			pvVertices->pos = m_BindMatrices[ i ] * pBone->m_Matrix * m_Verts[ i ].pos;
	}

	m_pVB->Unlock();
}

void CSkeleton::Load(const char* filename)
{
	FILE* file = fopen(filename, "rb");
	if (file == NULL)
	{
		DPrintf("CSkeleton::Load: Cannot load file %s\n", filename);
		return;
	}

	SkeletonHeader header;
	fread(&header, sizeof(header), 1, file);

	if (header.version != SKELETON_VERSION)
	{
		DPrintf("CSkeleton::Load: Model %s version %i is older than %i\n", 
			filename, header.version, SKELETON_VERSION);

		return;
	}

	m_Verts.SetSize(header.vertexcount);
	m_BoneInfluence.SetSize(header.vertexcount);

	fread(&m_Verts[0], header.vertexcount * sizeof(VertSkeleton), 1, file);
	fread(&m_BoneInfluence[0], header.vertexcount * sizeof(VertSkeleton_BoneInfluence), 1, file);
	
	for(int dummy=0;dummy<header.indexcount;dummy++)
	{
		int dummy2;
		fread(&dummy2, sizeof(dummy2), 1, file);
	}

	for( int i = 0; i < header.bonecount; i++ )
	{
		CBone* pBone = new CBone();
		fread(&pBone->m_Position, sizeof(Vec3), 1, file);
		fread(&pBone->m_Rotation, sizeof(Vec4), 1, file);
		fread(&pBone->m_Parent, sizeof(int), 1, file);
		m_Bones.Add(pBone);
	}

	fclose(file);

	GenerateBindMatrices();
}

void CSkeleton::GenerateVertexBuffer()
{
	m_pVB = renderer->CreateVertexBuffer();
	m_pVB->Create( &m_Verts[0],
		m_Verts.GetSize() * sizeof( VertSkeleton ), 
		VERTEX_FORMAT_POSITION | VERTEX_FORMAT_NORMAL | VERTEX_FORMAT_TEXCOORD0,
		VERTEX_BUFFER_DYNAMIC );
}

void CSkeleton::GenerateBindMatrices()
{
	Matrix4x4 boneMatrix;

	for( int i = 0; i < m_Bones.GetSize(); i++ )
	{
		boneMatrix = QuatRotateMatrix( m_Bones[ i ]->m_Rotation ) *
			TransformMatrix( m_Bones[ i ]->m_Position );

		boneMatrix = boneMatrix.Inverse();
		m_BindMatrices.Add( boneMatrix );
	}
}
