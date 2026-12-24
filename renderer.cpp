#include <stdlib.h>
#include <stdio.h>
#include <ASSERT.h>
#include <windows.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include "debug.h"
#include "renderer.h"
#include "fontmanager.h"

// Visuals
#include "visual_sprite.h"
#include "model.h"
#include "Skeleton.h"

struct SPlatformContext
{
    HWND hWnd;
    HDC hDC;
    HGLRC hRC;        
};

CRenderer* renderer = NULL;

// class constructor
CRenderer::CRenderer()
{
	memset(&viewport, 0, sizeof(viewport));
	context = NULL;
	flags=0;
	m_vertexcount=0;
}

// class destructor
CRenderer::~CRenderer()
{
	memset(&viewport, 0, sizeof(viewport));
	context = NULL;
}

void CRenderer::Init(void* window)
{
	// allocate context
	context = (SPlatformContext*)malloc( sizeof(SPlatformContext) );
	context->hWnd = (HWND)window;
	
	// create opengl context
	PIXELFORMATDESCRIPTOR pfd;
    int iFormat;

    /* get the device context (DC) */
    context->hDC = GetDC (context->hWnd);

    /* set the pixel format for the DC */
    ZeroMemory (&pfd, sizeof (pfd));
    pfd.nSize = sizeof (pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 24;
    pfd.cDepthBits = 16;
    pfd.iLayerType = PFD_MAIN_PLANE;
    iFormat = ChoosePixelFormat (context->hDC, &pfd);
    SetPixelFormat (context->hDC, iFormat, &pfd);

    /* create and enable the render context (RC) */
    context->hRC = wglCreateContext( context->hDC );
    wglMakeCurrent( context->hDC, context->hRC );
    
	/* Initialize texture container */
	texcontainer = new CTextureContainer();

	/* Initialize font manager */
	fontman.Init();

    /* Write GPU stuff */
    DPrintf("%s %s\n", glGetString(GL_VENDOR), glGetString(GL_RENDERER));
    DPrintf("OpenGL ver. %s\n", glGetString(GL_VERSION));
    
	/* Write renderer stuff */
	DPrintf("sizeof(CRenderer)=%i\n", sizeof(CRenderer));
	DPrintf("sizeof(CTexture)=%i\n", sizeof(CTexture));
	DPrintf("sizeof(CTextureContainer)=%i\n", sizeof(CTextureContainer));
	DPrintf("sizeof(CVertexBuffer)=%i\n", sizeof(CVertexBuffer));
	DPrintf("sizeof(CVisual_Sprite)=%i\n", sizeof(CVisual_Sprite));
	DPrintf("sizeof(CModel)=%i\n", sizeof(CModel));
	DPrintf("sizeof(SModelHeader)=%i\n", sizeof(SModelHeader));

    /* reset opengl errors */
    glGetError();
    
    /* Enable OpenGL states */
    glEnable(GL_TEXTURE_2D);
	//glBlendFunc(GL_SRC_ALPHA, GL_ONE);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void CRenderer::Shutdown()
{
	/* Destroy font manager */
	fontman.Shutdown();

	/* Destroy texture containter */
	delete texcontainer; texcontainer = NULL;

	// Release OpenGL
    wglMakeCurrent (NULL, NULL);
    wglDeleteContext (context->hRC);
    ReleaseDC (context->hWnd, context->hDC);
    
    // deallocate context
    free(context); context = NULL;
}

void CRenderer::AddVertex2(float x, float y)
{
	int idx = m_vertexcount++;
	m_vertex[idx].vertex.x = x;
	m_vertex[idx].vertex.y = y;
	m_vertex[idx].vertex.z = 0.0f;
	m_vertex[idx].texcoord.x = 0.0f;
	m_vertex[idx].texcoord.y = 0.0f;
	m_vertex[idx].color = 0xffffffff;
}

void CRenderer::AddVertex2Texcoord2(float x, float y, float s, float t)
{
	int idx = m_vertexcount++;
	m_vertex[idx].vertex.x = x;
	m_vertex[idx].vertex.y = y;
	m_vertex[idx].vertex.z = 0.0f;
	m_vertex[idx].texcoord.x = s;
	m_vertex[idx].texcoord.y = t;
	m_vertex[idx].color = 0xffffffff;
}

void CRenderer::AddVertex2Texcoord2Color4(float x, float y, float s, float t, uint color)
{
	int idx = m_vertexcount++;
	m_vertex[idx].vertex.x = x;
	m_vertex[idx].vertex.y = y;
	m_vertex[idx].vertex.z = 0.0f;
	m_vertex[idx].texcoord.x = s;
	m_vertex[idx].texcoord.y = t;
	m_vertex[idx].color = color;
}

void CRenderer::AddVertex2Color4(float x, float y, uint color)
{
	int idx = m_vertexcount++;
	m_vertex[idx].vertex.x = x;
	m_vertex[idx].vertex.y = y;
	m_vertex[idx].vertex.z = 0.0f;
	m_vertex[idx].texcoord.x = 0.0f;
	m_vertex[idx].texcoord.y = 0.0f;
	m_vertex[idx].color = color;
}

void CRenderer::AddVertex3(float x, float y, float z)
{
	int idx = m_vertexcount++;
	m_vertex[idx].vertex.x = x;
	m_vertex[idx].vertex.y = y;
	m_vertex[idx].vertex.z = z;
	m_vertex[idx].texcoord.x = 0.0f;
	m_vertex[idx].texcoord.y = 0.0f;
	m_vertex[idx].color = 0xffffffff;
}

void CRenderer::FlushVertex(EPrimitiveType type)
{
	if (type == PRIMITIVE_TYPE_LINES)
		glBegin(GL_LINES);
	else if (type == PRIMITIVE_TYPE_TRIANGLES)
		glBegin(GL_TRIANGLES);
	else if (type == PRIMITIVE_TYPE_QUAD)
		glBegin(GL_QUADS);
	else
		DError("wrong primitive type");

	for (int i = 0; i < m_vertexcount; i++)
	{
		glColor4ubv((const GLubyte*)&m_vertex[i].color);
		glTexCoord2f(m_vertex[i].texcoord.x, m_vertex[i].texcoord.y);
		glVertex3f(m_vertex[i].vertex.x, m_vertex[i].vertex.y, m_vertex[i].vertex.z);
	}

	glEnd();

	m_vertexcount = 0;
}

void CRenderer::DrawVertexBuffer(CVertexBuffer* vbuf, uint vertexcount, uint stride)
{
	vbuf->Bind();
	glDrawArrays(GL_TRIANGLES, 0, vertexcount);
	vbuf->Unbind();
}

void CRenderer::DrawLine(float x1, float y1, float x2, float y2, uint color)
{
	SetTexture(NULL);

	SetPolygonMode(false);

	Set2DProjection(true);

	AddVertex2Color4(x1, y1, color);
	AddVertex2Color4(x2, y2, color);
	FlushVertex(PRIMITIVE_TYPE_LINES);

	SetIdentityProjection();
}

void CRenderer::DrawRectColoredWire(float x, float y, float w, float h, uint color)
{
	SetTexture(NULL);

	SetPolygonMode(false);

	Set2DProjection(true);

	AddVertex2Color4(x, y, color);
	AddVertex2Color4(x + w, y, color);
	AddVertex2Color4(x + w, y + h, color);
	AddVertex2Color4(x, y + h, color);
	FlushVertex(PRIMITIVE_TYPE_QUAD);

	SetIdentityProjection();
}

void CRenderer::DrawTile(CTexture* texture, float x, float y, float w, float h, float s1, float t1, float s2, float t2)
{
	SetTexture(texture);

	SetPolygonMode(true);
	Set2DProjection(true);
	
	AddVertex2Texcoord2(x, y, s1, t1);
	AddVertex2Texcoord2(x + w, y, s2, t1);
	AddVertex2Texcoord2(x + w, y + h, s2, t2);
	AddVertex2Texcoord2(x, y + h, s1, t2);
	FlushVertex(PRIMITIVE_TYPE_QUAD);

	SetIdentityProjection();
}

void CRenderer::DrawTileColored(CTexture* texture, float x, float y, float w, float h, float s1, float t1, float s2, float t2, uint color)
{
	SetTexture(texture);

	SetPolygonMode(true);
	Set2DProjection(true);

	AddVertex2Texcoord2Color4(x, y, s1, t1,color);
	AddVertex2Texcoord2Color4(x + w, y, s2, t1,color);
	AddVertex2Texcoord2Color4(x + w, y + h, s2, t2,color);
	AddVertex2Texcoord2Color4(x, y + h, s1, t2,color);
	FlushVertex(PRIMITIVE_TYPE_QUAD);

	SetIdentityProjection();
}

void CRenderer::SetProjection(bool thirddim)
{
	if (thirddim)
	{
		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
	}
	else
	{
		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		glOrtho((float)viewport.x, (float)viewport.width, (float)viewport.height, (float)viewport.y, -1.0f, 1.0f);
	}
}

void CRenderer::DrawTexture(CTexture* texture, float x, float y, float w, float h)
{
	SetTexture(texture);
	
	SetPolygonMode(true);
	
	Set2DProjection(true);

	AddVertex2Texcoord2(x, y, 0.0f, 0.0f);
	AddVertex2Texcoord2(x+w, y, 1.0f, 0.0f);
	AddVertex2Texcoord2(x+w, y+h, 1.0f, 1.0f);
	AddVertex2Texcoord2(x, y+h, 0.0f, 1.0f);
	FlushVertex(PRIMITIVE_TYPE_QUAD);
}

void CRenderer::DrawTextureColored(CTexture* texture, float x, float y, float w, float h, uint color)
{
	SetTexture(texture);

	SetPolygonMode(true);

	Set2DProjection(true);

	AddVertex2Texcoord2Color4(x, y, 0.0f, 0.0f, color);
	AddVertex2Texcoord2Color4(x + w, y, 1.0f, 0.0f, color);
	AddVertex2Texcoord2Color4(x + w, y + h, 1.0f, 1.0f, color);
	AddVertex2Texcoord2Color4(x, y + h, 0.0f, 1.0f, color);
	FlushVertex(PRIMITIVE_TYPE_QUAD);
}

/*

void CRenderer::DrawTexture(CTexture* texture, float x, float y, float w, float h)
{
	SetTexture(texture);

	SetPolygonMode(true);

	Set2DProjection(true);



	glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 0.0f); glVertex2f(x, y);
		glTexCoord2f(1.0f, 0.0f); glVertex2f(x+w, y);
		glTexCoord2f(1.0f, 1.0f); glVertex2f(x+w, y+h);
		glTexCoord2f(0.0f, 1.0f); glVertex2f(x,y+h);
	glEnd();


	//AddVertex2Texcoord2(x, y, 0.0f, 0.0f);
	//AddVertex2Texcoord2(x+w, y, 1.0f, 0.0f);
	//AddVertex2Texcoord2(x+w, y+h, 1.0f, 1.0f);
	//AddVertex2Texcoord2(x, y+h, 0.0f, 1.0f);
	//FlushVertex(PRIMITIVE_TYPE_QUAD);

	SetIdentityProjection();
}

void CRenderer::DrawTextureRot(CTexture* texture, float x, float y, float w, float h, float angle)
{
	SetTexture(texture);	
	
	glPolygonMode(GL_BACK, GL_FILL);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho((float)viewport.x, (float)viewport.width, (float)viewport.height, (float)viewport.y, -1.0f, 1.0f);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	//glTranslatef(x, y, 0.0f);
	glRotatef(angle, 0.0f, 0.0f, 1.0f );	
	//glTranslatef(-x, -y, 0.0f);
	
	glBegin(GL_QUADS);
  		glTexCoord2f(0.0f, 0.0f); glVertex2f(x, y); 
    	glTexCoord2f(1.0f, 0.0f); glVertex2f(x+w, y); 
    	glTexCoord2f(1.0f, 1.0f); glVertex2f(x+w, y+h); 
    	glTexCoord2f(0.0f, 1.0f); glVertex2f(x,y+h);
	glEnd();

	glLoadIdentity();
	
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
}

void CRenderer::DrawTextureRotScale(CTexture* texture, float x, float y, float w, float h, float angle, float scale)
{
	SetTexture(texture);	
	
	glPolygonMode(GL_BACK, GL_FILL);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho((float)viewport.x, (float)viewport.width, (float)viewport.height, (float)viewport.y, -1.0f, 1.0f);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glTranslatef(x, y, 0.0f);
	glRotatef(angle, 0.0f, 0.0f, 1.0f );	
	glTranslatef(-x, -y, 0.0f);

	glScalef( scale, scale, scale );
	
	glBegin(GL_QUADS);
  		glTexCoord2f(0.0f, 0.0f); glVertex2f(x, y); 
    	glTexCoord2f(1.0f, 0.0f); glVertex2f(x+w, y); 
    	glTexCoord2f(1.0f, 1.0f); glVertex2f(x+w, y+h); 
    	glTexCoord2f(0.0f, 1.0f); glVertex2f(x,y+h);
	glEnd();

	glLoadIdentity();
	
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
}

*/



void CRenderer::DrawScreenOverlay(float r, float g, float b, float a)
{
	SetAlphaBlend(true);
	SetBlackAlpha(true);

	glPushAttrib(GL_CURRENT_BIT);
	glColor4f(r, g, b, a);

	uint color = COLOR_RGBA(uint(r * 255.0f), uint(g * 255.0f), uint(b * 255.0f), uint(a * 255.0f));

	DrawTextureColored(NULL, 0.0f, 0.0f, (float)viewport.width, (float)viewport.height, color);

	glPopAttrib();

	SetBlackAlpha(false);

}

void CRenderer::PushTransformMatrix()
{
	// Change model matrix
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}
	
void CRenderer::Translate(float x, float y, float z)
{
	glTranslatef(x, y, z);
}

void CRenderer::RotateZ(float angle)
{
	glRotatef(angle, 0.0f, 0.0f, 1.0f);
}

void CRenderer::Scale(float scale)
{
	glScalef( scale, scale, scale );
}

void CRenderer::PopTransformMatrix()
{
	// Change model matrix
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void CRenderer::SetAlphaBlend(bool enable)
{
	enable ? glEnable(GL_BLEND) : glDisable(GL_BLEND);
}

void CRenderer::SetViewport(int x, int y, int width, int height)
{
	viewport.x = x;
	viewport.y = y;
	viewport.width = width;
	viewport.height = height;
	
	glViewport(x, y, width, height);
}

void CRenderer::SetTexture(CTexture* texture)
{
	glBindTexture(GL_TEXTURE_2D, texture ? texture->handle : 0);
}

void CRenderer::SetPolygonMode(bool solid)
{
	if (solid)
	{
		RemoveRenderFlag(RENDER_FILL_WIRE);
		SetRenderFlag(RENDER_FILL_SOLID);
	}
	else
	{
		RemoveRenderFlag(RENDER_FILL_SOLID);
		SetRenderFlag(RENDER_FILL_WIRE);
	}
}

void CRenderer::SetRenderFlag(uint flag)
{
	// already active
	if (flags & flag)
		return;

	flags |= flag;
	UpdateRendererState();
}

void CRenderer::RemoveRenderFlag(uint flag)
{
	// don't have flag
	if (!(flags & flag))
		return;

	flags &= ~flag;
	UpdateRendererState();
}

void CRenderer::BeginFrame()
{
	// FRAME BEGIN	
    //glClearColor (0.0f, 0.0f, 0.0f, 0.0f);
	glClearColor (0.0f, 0.0f, 1.0f, 1.0f);
    glClear (GL_COLOR_BUFFER_BIT);

}

void CRenderer::EndFrame()
{
}

void CRenderer::Present()
{
	ASSERT(context);
	SwapBuffers(context->hDC);
}

void* CRenderer::Win32_GetWindow()
{
	return context->hWnd;
}

// Visual factory
CVisual* CRenderer::CreateVisual(EVisualType type)
{
	CVisual* visual = NULL;
	
    switch (type)
    {
    case VISUAL_SPRITE:
    	visual = new CVisual_Sprite();
    	break;
	case VISUAL_MODEL:
		visual = new CModel();
    	break;
	case VISUAL_SKELETON:
		visual = new CSkeleton();
    	break;
    }

	ASSERT(visual);
    return visual;
}

CTexture* CRenderer::CreateTexture()
{
	return new CTexture();
}

CVertexBuffer* CRenderer::CreateVertexBuffer()
{
	return new CVertexBuffer();
}

void CRenderer::UpdateRendererState()
{
	if (flags & RENDER_BLACK_AS_ALPHA)
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);
	else
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	if (flags & RENDER_2D_PROJECTION)
		SetProjection(false);

	if (flags & RENDER_FILL_SOLID)
		glPolygonMode(GL_BACK, GL_FILL);

	if (flags& RENDER_FILL_WIRE)
		glPolygonMode(GL_BACK, GL_LINE);

	// TEMPORARY FLAGS !!!

	if (flags & RENDER_IDENTITY_PROJECTION)
	{
		IdentityProjection();

		RemoveRenderFlag(RENDER_IDENTITY_PROJECTION);
	}
}

void CRenderer::IdentityProjection()
{
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
}

////////////////////
// base visual class

CVisual::CVisual()
{
}

CVisual::~CVisual()
{
}

void CVisual::Render(const SRenderData* rnd_data)
{
}

void CVisual::Load(const char* filename)
{
}

////////////////////
// Debug utils class

static CDebugUtils s_debugUtils;
CDebugUtils* debugUtils = &s_debugUtils;

CDebugUtils::CDebugUtils()
{
}

CDebugUtils::~CDebugUtils()
{
}

void CDebugUtils::DrawLine(float x1, float y1, float x2, float y2, uint color)
{
	SDbgLine line;
	line.x1=x1;
	line.y1=y1;
	line.x2=x2;
	line.y2=y2;
	line.color=color;
	lines.Add(line);
}
	
void CDebugUtils::Flush()
{
	int numLines = lines.GetSize();
	for (int i = 0; i < numLines; i++)
	{
		renderer->DrawLine(lines[i].x1, 
			lines[i].y1,
			lines[i].x2,
			lines[i].y2,
			lines[i].color);
	}

	lines.RemoveAll();
}