#ifndef CRENDERER_H
#define CRENDERER_H

#include "types.h"
#include "array.h"
#include "lemath.h"

#define COLOR_RGBA(r,g,b,a) \
    ((uint)((((a)&0xff)<<24)|(((b)&0xff)<<16)|(((g)&0xff)<<8)|((r)&0xff)))

enum EPixelFormat
{
	PIXEL_FORMAT_UNKNOWN,
	PIXEL_FORMAT_RGBA8,
	
	// Should be last
	PIXEL_FORMAT_COUNT
};

enum EVisualType
{
    VISUAL_SPRITE,
    VISUAL_MODEL,
	VISUAL_SKELETON
};

enum ERenderFlags
{
	RENDER_2DFX_HIGHLIGHT = 1 << 1,
	RENDER_BLACK_AS_ALPHA = 1 << 2,
	RENDER_2D_PROJECTION = 1 << 3,
	RENDER_FILL_WIRE = 1 << 4,
	RENDER_FILL_SOLID = 1 << 5,
	RENDER_IDENTITY_PROJECTION = 1 << 6,
};

enum EVertexBufferFlags
{
	VERTEX_BUFFER_STATIC, 		/* Buffer content will never change. */
	VERTEX_BUFFER_DYNAMIC,		/* Buffer requires dynamic memory usage and allow writting in to it.  */
	VERTEX_BUFFER_MAX
};

enum EVertexFormat
{
	VERTEX_FORMAT_POSITION = 1 << 1,		// Float 3
	VERTEX_FORMAT_NORMAL = 1 << 2,		// Float 3
	VERTEX_FORMAT_COLOR = 1 << 3,			// UINT
	VERTEX_FORMAT_TEXCOORD0 = 1 << 4,		// Float 2
	VERTEX_FORMAT_TEXCOORD1 = 1 << 5,		// Float 2
};

enum EVertexBufferLockFlags
{
	VERTEX_BUFFER_LOCK_READONLY = 0x001,
	VERTEX_BUFFER_LOCK_WRITEONLY = 0x002,
	VERTEX_BUFFER_LOCK_NOOVERWRITE = 0x004,
};

enum EPrimitiveType
{
	PRIMITIVE_TYPE_LINES, 
	PRIMITIVE_TYPE_TRIANGLES, 
	PRIMITIVE_TYPE_QUAD, 
	PRIMITIVE_TYPE_MAX
};

/* Forward declaration */
struct SPlatformContext;
class CRenderer;

/*
 * Viewport structure.
 */
struct SViewport
{
	int x, y, width, height;
};

/*
 * Basic rendering vertex structure.
 */
struct SBasicVertex
{
	Vec3 vertex;
	Vec2 texcoord;
	uint color;
};

/*
 * Rendering data structure.
 */
struct SRenderData
{
	Vec3 position;
	Vec3 rotation;
	float scale;
};

/*
 * Texture class.
 */
class CTexture
{
	friend class CRenderer;
public:
	CTexture();
	virtual ~CTexture();
	
	virtual bool LoadFromFile(const char* path);
	
	int GetWidth() { return width; }
	int GetHeight() { return height; }
	
protected:
	int width;
	int height;
	uint handle;
	EPixelFormat format;
};

/*
 * Texture containter class.
 */
class CTextureContainer
{
public:
	CTextureContainer();
	~CTextureContainer();

	CTexture* LoadTexture(const char* filename);

private:
	struct STextureEntry
	{
		char filename[256];
		CTexture* texture;
	};

	TArray<STextureEntry> textures;
};

extern CTextureContainer* texcontainer;

/*
 * Vertex buffer class.
 */
class CVertexBuffer
{
public:
	CVertexBuffer();
	virtual ~CVertexBuffer();

	virtual void Create( void* data, uint size, uint format, EVertexBufferFlags flags );
	virtual void Destroy();

	virtual void Bind();
	virtual void Unbind();

	virtual bool Lock( uint lockFlags, void **ppData );
	virtual void Unlock();

	uint GetVertexBufferFormat();

protected:
	void* bufdata;
	uint bufsize;

protected:
	uint bufformat;
};

/*
 * Dynamic vertex buffer class.
 */
class CDynVertexBuffer
{
public:
	CDynVertexBuffer();
	~CDynVertexBuffer();

	void Lock();
	void Unlock();

	void Render();

private:
	
};

/*
 * Base visual class.
 */
class CVisual
{
public:
    CVisual();
    virtual ~CVisual();
    
    virtual void Render(const SRenderData* rnd_data);
    virtual void Load(const char* filename);
};

/*
 * Renderer class.
 */
class CRenderer
{
public:
    // class constructor
    CRenderer();
    // class destructor
	virtual ~CRenderer();
    
	virtual void Init(void* window);
	virtual void Shutdown();
    
	// Vertex
	void AddVertex2(float x, float y);
	void AddVertex2Texcoord2(float x, float y, float s, float t);
	void AddVertex2Texcoord2Color4(float x, float y, float s, float t, uint color);
	void AddVertex2Color4(float x, float y, uint color);
	void AddVertex3(float x, float y, float z);
	virtual void FlushVertex(EPrimitiveType type);

    // Rendering
	virtual void DrawVertexBuffer(CVertexBuffer* vbuf, uint vertexcount, uint stride);
	void DrawLine(float x1, float y1, float x2, float y2, uint color);
	void DrawRectColoredWire(float x, float y, float w, float h, uint color);
	void DrawTile(CTexture* texture, float x, float y, float w, float h, float s1, float t1, float s2, float t2);
	void DrawTileColored(CTexture* texture, float x, float y, float w, float h, float s1, float t1, float s2, float t2, uint color);
    void DrawTexture(CTexture* texture, float x, float y, float w, float h);
    void DrawTextureColored(CTexture* texture, float x, float y, float w, float h, uint color);

	// Special Effects
	virtual void DrawScreenOverlay(float r, float g, float b, float a);

	// Matrix API
	virtual void PushTransformMatrix();
	virtual void Translate(float x, float y, float z);
	virtual void RotateZ(float angle);
	virtual void Scale(float scale);
	virtual void PopTransformMatrix();

	virtual void SetAlphaBlend(bool enable);
    
    virtual void SetViewport(int x, int y, int width, int height);
    virtual void SetTexture(CTexture* texture);

	// Render Flags
	void Set2DHighlight(bool enable) { enable ? SetRenderFlag(RENDER_2DFX_HIGHLIGHT) : RemoveRenderFlag(RENDER_2DFX_HIGHLIGHT); }
	void SetBlackAlpha(bool enable) { enable ? SetRenderFlag(RENDER_BLACK_AS_ALPHA) : RemoveRenderFlag(RENDER_BLACK_AS_ALPHA); }
	void Set2DProjection(bool enable) { enable ? SetRenderFlag(RENDER_2D_PROJECTION) : RemoveRenderFlag(RENDER_2D_PROJECTION); }
	void SetIdentityProjection() { SetRenderFlag(RENDER_IDENTITY_PROJECTION); }
	void SetPolygonMode(bool solid);
    
	void SetRenderFlag(uint flag);
	void RemoveRenderFlag(uint flag);

	virtual void BeginFrame();
	virtual void EndFrame();
	
	virtual void Present();

	virtual void SetProjection(bool thirddim);
    
    const SViewport& GetViewport() { return viewport; }
    
	// WinAPI
	virtual void* Win32_GetWindow();

    // Visual factory
    CVisual* CreateVisual(EVisualType type);
    
    // Render object factory
    virtual CTexture* CreateTexture();
	virtual CVertexBuffer* CreateVertexBuffer();

protected:
	virtual void UpdateRendererState();

	void IdentityProjection();

protected:
	SViewport viewport;
	SPlatformContext* context;
	uint flags;

protected:
	SBasicVertex m_vertex[16];
	int m_vertexcount;
};

extern CRenderer* renderer;

/*
 * Debug utils class.
 */
class CDebugUtils
{
public:
	CDebugUtils();
	~CDebugUtils();

	void DrawLine(float x1, float y1, float x2, float y2, uint color);
	
	void Flush();

private:
	struct SDbgLine
	{
		float x1;
		float y1;
		float x2;
		float y2;
		uint color;
	};

	TArray<SDbgLine> lines;
};

extern CDebugUtils* debugUtils;

#endif // CRENDERER_H
