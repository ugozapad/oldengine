#ifndef CRND_D3D8_H
#define CRND_D3D8_H

#if 0

#include "debug.h"
#include "rnd_dx8.h"

#include "stb_image.h"
#include <fontmanager.h>


struct MATRIX {
	union {
		struct {
			float        _11, _12, _13, _14;
			float        _21, _22, _23, _24;
			float        _31, _32, _33, _34;
			float        _41, _42, _43, _44;

		};
		float m[4][4];
	};

	inline MATRIX& build_projection_ortho(float w, float h, float zn, float zf)
	{
		_11 = 2.0f / w;	_12 = 0;		_13 = 0;			_14 = 0;
		_21 = 0;		_22 = 2.0f / h;	_23 = 0;			_24 = 0;
		_31 = 0;		_32 = 0;		_33 = 1.0f / (zf - zn);	_34 = 0;
		_41 = 0;		_42 = 0;		_43 = zn / (zn - zf);	_44 = 1.0f;
		return *this;
	}
};

void myhrcheck(const char* _Message, const char* _File, unsigned _Line, HRESULT _Hresult)
{
	char szMessage[1024];
	sprintf(szMessage, "%s (HRESULT 0x%x)\n", _Message, _Hresult);
	myassert(szMessage, _File, _Line);
}

#define HR_CHECK(expr) \
	{ \
		HRESULT hr = expr; \
		if( hr != S_OK ) \
			myhrcheck( #expr, __FILE__, __LINE__, hr ); \
	}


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


static CRenderer_D3D s_Renderer_D3D;
CRenderer_D3D* g_pRenderer_D3D = &s_Renderer_D3D;

CRenderer_D3D::CRenderer_D3D()
{
	m_pD3D = NULL;
	m_pD3DDevice = NULL;
	m_hWnd = NULL;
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

void CRenderer_D3D::Init( void* window )
{
	m_hWnd = (HWND)window;
	ASSERT( m_hWnd );

	// Initialize Direct3D
	m_pD3D = Direct3DCreate9( D3D_SDK_VERSION );
	ASSERT( m_pD3D );

	int numAdapters = (int)m_pD3D->GetAdapterCount();
	DPrintf( "num available adapters: %d\n", numAdapters );

	UINT adapterToUse = D3DADAPTER_DEFAULT;
	D3DDEVTYPE deviceType = D3DDEVTYPE_HAL;

	for ( int i = 0; i < numAdapters; i++ )
	{
		D3DADAPTER_IDENTIFIER9 adapterIdentifier;
		m_pD3D->GetAdapterIdentifier( i, 0, &adapterIdentifier );

		// print adapter info
		DPrintf( "Found adapter: %d (%s)\n", i, adapterIdentifier.Description );
	
		// Look for 'NVIDIA PerfHUD' adapter
		// If it is present, override default settings
		//if ( strstr( adapterIdentifier.Description, "PerfHUD") != 0 )
		//{
		//	adapterToUse = i;
		//	deviceType = D3DDEVTYPE_REF;

		//	DPrintf( "Found NVIDIA PerfHUD adapter\n" );

		//	break;
		//}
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

		DPrintf( "T&L is not supported\n" );
	}
	else
	{
		bTNLSupported = true;

		DPrintf( "T&L is supported\n" );

		int vsVersionMajor = (((caps.VertexShaderVersion)>>8)&0xFF);
		int vsVersionMinor = (((caps.VertexShaderVersion)>>0)&0xFF);

		DPrintf( "Vertex shader version %d.%d\n", vsVersionMajor, vsVersionMinor );

		int psVersionMajor = (((caps.PixelShaderVersion)>>8)&0xFF);
		int psVersionMinor = (((caps.PixelShaderVersion)>>0)&0xFF);

		DPrintf( "Pixel shader version %d.%d\n", psVersionMajor, psVersionMinor );
	}

	// Create Direct3D device

	// get client rect of window
	RECT clientRect;
	GetClientRect( m_hWnd, &clientRect );

	// Fill present params structure
	D3DPRESENT_PARAMETERS d3dpp;
	memset( &d3dpp, 0, sizeof( d3dpp ) );
	d3dpp.Windowed               = TRUE;
	d3dpp.BackBufferCount        = 1;
	d3dpp.MultiSampleType        = D3DMULTISAMPLE_NONE;
	d3dpp.MultiSampleQuality     = 0;
	d3dpp.SwapEffect             = D3DSWAPEFFECT_DISCARD;
	d3dpp.EnableAutoDepthStencil = TRUE;
	d3dpp.hDeviceWindow          = m_hWnd;
	d3dpp.Flags                  = D3DPRESENTFLAG_DISCARD_DEPTHSTENCIL;
	d3dpp.AutoDepthStencilFormat = D3DFMT_D16;

	bool softwareProcessing = false;
	DPrintf( "Software Processing: %s\n", softwareProcessing ? "true" : "false" );

	if ( IsRefDeviceRequired() )
	{
		DPrintf( "... reference device required\n" );
		deviceType = D3DDEVTYPE_REF;
	}

	DWORD dwDeviceFlags = 0;
	if ( bTNLSupported  && !IsRefDeviceRequired() )
		 dwDeviceFlags |= D3DCREATE_HARDWARE_VERTEXPROCESSING;
	else
		 dwDeviceFlags |= D3DCREATE_SOFTWARE_VERTEXPROCESSING;

	HRESULT hr = m_pD3D->CreateDevice( adapterToUse, deviceType, m_hWnd,
									   dwDeviceFlags,
									   &d3dpp, &m_pD3DDevice );

	if ( FAILED( hr ) )
	{
		DError( "Failed to create Direct3D 9 device. HRESULT: 0x%x", hr );
	}

	RECT rect;
	GetClientRect( m_hWnd, &rect );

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



	/* Initialize texture container */
	texcontainer = new CTextureContainer();

	/* Initialize font manager */
	fontman.Init();
}

void CRenderer_D3D::Shutdown()
{
	/* Destroy font manager */
	fontman.Shutdown();

	/* Destroy texture containter */
	delete texcontainer; texcontainer = NULL;
}

void CRenderer_D3D::BeginFrame()
{
	HRESULT hr = m_pD3DDevice->TestCooperativeLevel();
	if ( hr == D3DERR_DEVICELOST )
	{
		DError( "CRenderer_D3D::BeginFrame: m_pD3DDevice->TestCooperativeLevel() D3DERR_DEVICELOST" );
	}

	// Clear the backbuffer and the zbuffer
	m_pD3DDevice->Clear( 0, NULL, D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER,
                         D3DCOLOR_XRGB(0,0,/*255*/0), 1.0f, 0 );

	m_pD3DDevice->BeginScene();
}

void CRenderer_D3D::EndFrame()
{
	// End the scene
	m_pD3DDevice->EndScene();
}

void CRenderer_D3D::Present()
{
	HR_CHECK( m_pD3DDevice->Present( 0, 0, 0, 0 ) );
}

void CRenderer_D3D::UpdateRendererState()
{
	//if (flags & RENDER_BLACK_AS_ALPHA)
	//	glBlendFunc(GL_SRC_ALPHA, GL_ONE);
	//else
	//	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	//if (flags & RENDER_2D_PROJECTION)
	//	SetProjection(false);

	//if (flags & RENDER_FILL_SOLID)
	//	glPolygonMode(GL_BACK, GL_FILL);

	//if (flags & RENDER_FILL_WIRE)
	//	glPolygonMode(GL_BACK, GL_LINE);

	//// TEMPORARY FLAGS !!!

	//if (flags & RENDER_IDENTITY_PROJECTION)
	//{
	//	IdentityProjection();

	//	RemoveRenderFlag(RENDER_IDENTITY_PROJECTION);
	//}

	if (flags & RENDER_2D_PROJECTION)
	{
		MATRIX matrix;
		matrix.build_projection_ortho((float)viewport.width, (float)viewport.height, -1.0f, 1.0f);

		HR_CHECK( m_pD3DDevice->SetTransform( D3DTS_PROJECTION, ( D3DMATRIX* )&matrix ) );
	}
}

bool CRenderer_D3D::IsRefDeviceRequired()
{
	bool isRequired = !!strstr( GetCommandLineA(), "-refdevice" );
	return isRequired;
}

CTexture* CRenderer_D3D::CreateTexture()
{
	return new CTexture_D3D();
}

CVertexBuffer* CRenderer_D3D::CreateVertexBuffer()
{
	return new CVertexBuffer_D3D();
}

void CRenderer_D3D::FlushVertex(EPrimitiveType type)
{
	D3DPRIMITIVETYPE pt;
	DWORD dwCount = 0;

	if (type == PRIMITIVE_TYPE_LINES)
	{
		pt = D3DPT_LINELIST;
		dwCount = m_vertexcount;
	}
	else if (type == PRIMITIVE_TYPE_TRIANGLES)
	{
		pt = D3DPT_TRIANGLELIST;
		dwCount = m_vertexcount / 3;
	}
	else if (type == PRIMITIVE_TYPE_QUAD)
	{
		pt = D3DPT_TRIANGLESTRIP;
		dwCount = m_vertexcount;
	}
	else
		DError("wrong primitive type");

	


	//for (int i = 0; i < m_vertexcount; i++)
	//{
	//	glColor4ubv((const GLubyte*)&m_vertex[i].color);
	//	glTexCoord2f(m_vertex[i].texcoord.x, m_vertex[i].texcoord.y);
	//	glVertex3f(m_vertex[i].vertex.x, m_vertex[i].vertex.y, m_vertex[i].vertex.z);
	//}

	//glEnd();

	HR_CHECK( m_pD3DDevice->SetFVF( D3DFVF_XYZ|D3DFVF_TEX0|D3DFVF_DIFFUSE ) );
	HR_CHECK( m_pD3DDevice->DrawPrimitiveUP( pt, dwCount, m_vertex, sizeof( SBasicVertex ) ) );

	m_vertexcount = 0;
}

void CRenderer_D3D::DrawVertexBuffer(CVertexBuffer* vbuf, uint vertexcount, uint stride)
{
	CVertexBuffer_D3D* pD3DVBuf = (CVertexBuffer_D3D*)vbuf;

	uint format = vbuf->GetVertexBufferFormat();

	DWORD dwFVF = 0;

	if (format & VERTEX_FORMAT_POSITION)
		dwFVF |= D3DFVF_XYZ;
	if (format & VERTEX_FORMAT_COLOR)
		dwFVF |= D3DFVF_DIFFUSE;
	if (format & VERTEX_FORMAT_TEXCOORD0)
		dwFVF |= D3DFVF_TEX0;
	if (format & VERTEX_FORMAT_TEXCOORD1)
		dwFVF |= D3DFVF_TEX1;

	HR_CHECK( m_pD3DDevice->SetStreamSource( 0, pD3DVBuf->m_pVB, 0, stride ) );

	HR_CHECK( m_pD3DDevice->DrawPrimitive( D3DPT_TRIANGLELIST, 0, vertexcount / 3 ) );

	HR_CHECK( m_pD3DDevice->SetStreamSource( 0, 0, 0, 0 ) );
}

void* CRenderer_D3D::Win32_GetWindow()
{
	return m_hWnd;
}

CTexture_D3D::CTexture_D3D() :
	CTexture()
{
	m_pTexture = NULL;
}

CTexture_D3D::~CTexture_D3D()
{
	Destroy();
}

void CTexture_D3D::Destroy()
{
	if (m_pTexture)
	{
		m_pTexture->Release();
		m_pTexture = NULL;
	}
}

bool CTexture_D3D::LoadFromFile( const char* pPath )
{
	// Load texture 
	HR_CHECK( XCreateTextureFromFile( g_pRenderer_D3D->m_pD3DDevice, pPath, &m_pTexture ) );

	GetTextureSize( 0, &width, &height );

	return true;
}

void CTexture_D3D::GetTextureSize( int iLevel, int* pWidth, int* pHeight )
{
	ASSERT( pWidth );
	ASSERT( pHeight );
	ASSERT( m_pTexture );

	D3DSURFACE_DESC desc;
	memset( &desc, 0, sizeof( desc ) );

	HR_CHECK( m_pTexture->GetLevelDesc( iLevel, &desc ) );

	*pWidth = desc.Width;
	*pHeight = desc.Height;
}

CVertexBuffer_D3D::CVertexBuffer_D3D() : CVertexBuffer()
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
	bufsize = size;
	bufformat = format;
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

