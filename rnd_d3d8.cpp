#ifndef CRND_D3D8_H
#define CRND_D3D8_H

#include "renderer.h"

#include "stb_image.h"

#if 1

#define HR_CHECK(expr) \
	{ \
		HRESULT hr = expr; \
		if( hr != S_OK ) \
			myassert( #expr, __FILE__, __LINE__ ); \
	}

#include <d3d9.h>
#pragma comment(lib,"d3d9.lib")

// Texture Loader (replace of D3DX)
HRESULT XCreateTextureFromFile(LPDIRECT3DDEVICE9 pDevice,
	LPCTSTR pSrcFile,
	LPDIRECT3DTEXTURE9* ppTexture)
{
	HRESULT hr = S_OK;
	int iWidth;
	int iHeight;
	int iChannels;
	stbi_uc *pImage;
	stbi_uc *pImageData;
	UCHAR *pLockedImage;
	IDirect3DTexture9 *pTexture;
	D3DLOCKED_RECT lockedRect;

	// Load an image data.
	pImage = stbi_load( pSrcFile, &iWidth, &iHeight, &iChannels, STBI_rgb_alpha );
	if ( !pImage )
	{
		hr = HRESULT_FROM_WIN32( ERROR_FILE_NOT_FOUND );
		return hr;
	}

	pImageData = pImage;

	// Create a D3D Texture
	hr = pDevice->CreateTexture( iWidth, iHeight, 0, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &pTexture, NULL );
	if ( FAILED( hr ) )
	{
		stbi_image_free(pImage);
		return hr;
	}
	
	// Map a Texture Object
	hr = pTexture->LockRect( 0, &lockedRect, NULL, 0 );
	if ( FAILED( hr ) )
	{
		stbi_image_free(pImage);
		return hr;
	}

	// Fill Texture memory
	for ( int i = 0; i < iHeight; i++ )
	{
		pLockedImage = ( UCHAR *)lockedRect.pBits + i * lockedRect.Pitch;
		for ( int j = 0; j < iWidth; j++ )
		{
			*pLockedImage++ = pImageData[ 2 ];
			*pLockedImage++ = pImageData[ 1 ];
			*pLockedImage++ = pImageData[ 0 ];
			*pLockedImage++ = pImageData[ 3 ];
			pImageData += 4;
		}
	}
	
	// Unlock
	hr = pTexture->UnlockRect( 0 );
	if ( FAILED( hr ) )
		return hr;

	stbi_image_free( pImage );

	if ( ppTexture )
		 *ppTexture = pTexture;

	return hr;
}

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

class CRenderer_D3D 
{
public:
	IDirect3D9* 		m_pD3D;
	IDirect3DDevice9* 	m_pD3DDevice;
	
public:
	CRenderer_D3D();
	~CRenderer_D3D();

	void Init( HWND hWnd );
	void Shutdown();

	CVertexBuffer* CreateVertexBuffer();

	void DrawVertexBuffer(CVertexBuffer* vbuf, uint vertexcount);

private:
	bool IsReferenceDevRequired();
};

static CRenderer_D3D s_Renderer_D3D;
CRenderer_D3D* g_pRenderer_D3D = &s_Renderer_D3D;

CRenderer_D3D::CRenderer_D3D()
{
	m_pD3D = NULL;
	m_pD3DDevice = NULL;
	g_pRenderer_D3D = this;
}

CRenderer_D3D::~CRenderer_D3D()
{
	if (m_pD3DDevice)
	{
		m_pD3DDevice->Release();
		m_pD3DDevice = NULL;
	}
	
	if (m_pD3D)
	{
		m_pD3D->Release();
		m_pD3D = NULL;
	}
	g_pRenderer_D3D = NULL;
}

void CRenderer_D3D::Init( HWND hWnd )
{
	// Initialize Direct3D
	m_pD3D = Direct3DCreate9( D3D_SDK_VERSION );
	ASSERT( m_pD3D );

	int numAdapters = (int)m_pD3D->GetAdapterCount();
	//DPrintf( "num available adapters: %d\n", numAdapters );

	UINT adapterToUse = D3DADAPTER_DEFAULT;
	D3DDEVTYPE deviceType = D3DDEVTYPE_HAL;

	for ( int i = 0; i < numAdapters; i++ )
	{
		D3DADAPTER_IDENTIFIER9 adapterIdentifier;
		m_pD3D->GetAdapterIdentifier( i, 0, &adapterIdentifier );

		// print adapter info
		//DPrintf( "adapter %d: %s\n", i, adapterIdentifier.Description );
	
		// Look for 'NVIDIA PerfHUD' adapter
		// If it is present, override default settings
		if ( strstr( adapterIdentifier.Description, "PerfHUD") != 0 )
		{
			adapterToUse = i;
			deviceType = D3DDEVTYPE_REF;

			//DPrintf( "Found NVIDIA PerfHUD adapter\n" );

			break;
		}
	}

	D3DCAPS9 caps;
	m_pD3D->GetDeviceCaps( 0, D3DDEVTYPE_HAL, &caps );

	// If device doesn't support HW T&L (Hardware Transform and Lighting) or doesn't  
    // support 1.1 vertex shaders in HW then switch to SWVP.

	bool bTNLSupported = false;

    if( (caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) == 0 ||
         caps.VertexShaderVersion < D3DVS_VERSION(1,1) )
	{
		bTNLSupported = false;

		//DPrintf( "T&L is not supported\n" );
	}
	else
	{
		bTNLSupported = true;

		//DPrintf( "T&L is supported\n" );

		int vsVersionMajor = (((caps.VertexShaderVersion)>>8)&0xFF);
		int vsVersionMinor = (((caps.VertexShaderVersion)>>0)&0xFF);

		//DPrintf( "Vertex shader version %d.%d\n", vsVersionMajor,
		//	vsVersionMinor );

		int psVersionMajor = (((caps.PixelShaderVersion)>>8)&0xFF);
		int psVersionMinor = (((caps.PixelShaderVersion)>>0)&0xFF);

		//DPrintf( "Pixel shader version %d.%d\n", psVersionMajor,
		//	psVersionMinor );
	}

	// Create Direct3D device

	// get client rect of window
	RECT clientRect;
	GetClientRect( hWnd, &clientRect );

	// Fill present params structure
	D3DPRESENT_PARAMETERS d3dpp;
	memset( &d3dpp, 0, sizeof( d3dpp ) );
	d3dpp.Windowed               = TRUE;
	d3dpp.BackBufferCount        = 1;
	d3dpp.MultiSampleType        = D3DMULTISAMPLE_NONE;
	d3dpp.MultiSampleQuality     = 0;
	d3dpp.SwapEffect             = D3DSWAPEFFECT_DISCARD;
	d3dpp.EnableAutoDepthStencil = TRUE;
	d3dpp.hDeviceWindow          = hWnd;
	d3dpp.Flags                  = D3DPRESENTFLAG_DISCARD_DEPTHSTENCIL;
	d3dpp.AutoDepthStencilFormat = D3DFMT_D16;

	bool softwareProcessing = false;
	//DPrintf( "Software Processing: %s\n", softwareProcessing ? "true" : "false" );

	if ( IsReferenceDevRequired() )
	{
		//DPrintf( "... reference device required\n" );
		deviceType = D3DDEVTYPE_REF;
	}

	DWORD dwDeviceFlags = 0;
	if ( bTNLSupported  && !IsReferenceDevRequired() )
		 dwDeviceFlags |= D3DCREATE_HARDWARE_VERTEXPROCESSING;
	else
		 dwDeviceFlags |= D3DCREATE_SOFTWARE_VERTEXPROCESSING;

	HRESULT hr = m_pD3D->CreateDevice( adapterToUse, deviceType, hWnd,
									   dwDeviceFlags,
									   &d3dpp, &m_pD3DDevice );

	if ( FAILED( hr ) )
	{
		//DError( "Failed to create Direct3D 9 device. HRESULT: 0x%x", hr );
	}

	RECT rect;
	GetClientRect( hWnd, &rect );

	D3DVIEWPORT9 vp;
	vp.X      = 0;
	vp.Y      = 0;
	vp.Width  = rect.right;
	vp.Height = rect.bottom;
	vp.MinZ   = 0.0f;
	vp.MaxZ   = 1.0f;
	m_pD3DDevice->SetViewport( &vp );
	
	// Turn off culling
	m_pD3DDevice->SetRenderState( D3DRS_CULLMODE, D3DCULL_NONE );

	// Turn off D3D lighting
	m_pD3DDevice->SetRenderState( D3DRS_LIGHTING, FALSE );

	// Turn on the zbuffer
	m_pD3DDevice->SetRenderState( D3DRS_ZENABLE, TRUE );

	// Turn off the zbuffer
	m_pD3DDevice->SetRenderState( D3DRS_ZENABLE, FALSE );
}

bool CRenderer_D3D::IsReferenceDevRequired()
{
	bool isRequired = !!strstr( GetCommandLineA(), "-refdevice" );
	return isRequired;
}

CVertexBuffer* CRenderer_D3D::CreateVertexBuffer()
{
	return new CVertexBuffer_D3D();
}

void CRenderer_D3D::DrawVertexBuffer(CVertexBuffer* vbuf, uint vertexcount)
{
	/*
	    STDMETHOD(DrawPrimitiveVB)(THIS_ D3DPRIMITIVETYPE primitive_type, struct IDirect3DVertexBuffer7 *vb,
            DWORD start_vertex, DWORD vertex_count, DWORD flags) PURE;
    */
	
	//IDirect3DVertexBuffer7 *vb = NULL; // ( (CVertexBuffer_DX7*) vbuf)->vbuf;
	
	
	//g_pD3DDevice->DrawPrimitiveVB(D3DPT_TRIANGLELIST, vb, 0, vertexcount, 0);
}

CVertexBuffer_D3D::CVertexBuffer_D3D()
{
	m_pVB = NULL;
	m_flags = VERTEX_BUFFER_MAX;
}

CVertexBuffer_D3D::~CVertexBuffer_D3D()
{
	Destroy();
}

void CVertexBuffer_D3D::Create( void* pData, uint size, uint format, EVertexBufferFlags flags )
{
	m_flags = flags;

	DWORD dwFVF = 0;

	if (format & VERTEX_FORMAT_POSITION)
		dwFVF |= D3DFVF_XYZ;
	if (format & VERTEX_FORMAT_COLOR)
		dwFVF |= D3DFVF_DIFFUSE;
	if (format & VERTEX_FORMAT_TEXCOORD0)
		dwFVF |= D3DFVF_TEX0;
	if (format & VERTEX_FORMAT_TEXCOORD1)
		dwFVF |= D3DFVF_TEX1;

	DWORD dwUsage = 0;
	if (m_flags & VERTEX_BUFFER_DYNAMIC)
		dwUsage = D3DUSAGE_DYNAMIC;

	HR_CHECK( g_pRenderer_D3D->m_pD3DDevice->CreateVertexBuffer( size, dwUsage, dwFVF, D3DPOOL_DEFAULT, &m_pVB, NULL ) );

	if (pData)
	{
		// lock buffer and copy vertices
		void* buf;
		HR_CHECK( m_pVB->Lock( 0, 0, &buf, D3DLOCK_DISCARD|D3DLOCK_NOSYSLOCK ) );
	
		memcpy(buf, pData, size);

		HR_CHECK( m_pVB->Unlock() );
	}
}

void CVertexBuffer_D3D::Destroy()
{
	if (m_pVB)
	{
		m_pVB->Release();
		m_pVB = NULL;
	}
}

void* CVertexBuffer_D3D::Lock( int sizeToLock )
{
	DWORD dwFlags = D3DLOCK_NOSYSLOCK;
	if (m_flags & VERTEX_BUFFER_DYNAMIC)
		dwFlags = D3DLOCK_DISCARD;

	void* pLockData = NULL;
	HR_CHECK( m_pVB->Lock( 0, sizeToLock, (void**)&pLockData, dwFlags ) );

	return pLockData;
}

void CVertexBuffer_D3D::Unlock()
{
	HR_CHECK( m_pVB->Unlock() );
}

#endif

#endif

