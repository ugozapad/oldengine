#ifndef RND_DX8_H
#define RND_DX8_H

#include "renderer.h"

#include <d3d9.h>

class CTexture_D3D : public CTexture
{
public:
	CTexture_D3D();
	~CTexture_D3D();

	void Destroy();

	bool LoadFromFile( const char* pPath );

	void GetTextureSize( int iLevel, int* pWidth, int* pHeight );

public:
	IDirect3DTexture9* m_pTexture;
};

class CVertexBuffer_D3D : public CVertexBuffer
{
public:
	CVertexBuffer_D3D();
	~CVertexBuffer_D3D();

	void Create( void* pData, uint size, uint format, EVertexBufferFlags flags );
	void Destroy();

	void* Lock( int sizeToLock );
	void Unlock();

	IDirect3DVertexBuffer9* m_pVB;
	EVertexBufferFlags m_flags;
};

class CRenderer_D3D : public CRenderer
{
public:
	IDirect3D9* 		m_pD3D;
	IDirect3DDevice9* 	m_pD3DDevice;
	HWND				m_hWnd;

public:
	CRenderer_D3D();
	~CRenderer_D3D();

	void Init( void* window );
	void Shutdown();

	void FlushVertex(EPrimitiveType type);

	void BeginFrame();
	void EndFrame();

	void Present();

	CTexture* CreateTexture();
	CVertexBuffer* CreateVertexBuffer();

	void DrawVertexBuffer(CVertexBuffer* vbuf, uint vertexcount, uint stride);


	void* Win32_GetWindow();

	void UpdateRendererState();

private:
	bool IsRefDeviceRequired();
};

extern CRenderer_D3D* g_pRenderer_D3D;

#endif