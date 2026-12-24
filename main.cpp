/**************************
 * Includes
 *
 **************************/
 
#include <stdio.h>
#include <windows.h>
#include <gl/gl.h>
#include "debug.h"
#include "input.h"
#include "renderer.h"
#include "timer.h"
#include "game.h"
#include "console.h"
#include "Resource.h"

/**************************
 * Function Declarations
 *
 **************************/

LRESULT CALLBACK WndProc (HWND hWnd, UINT message,WPARAM wParam, LPARAM lParam);
void InitConsole();
void LoadSettings(int* width, int* height);
void Key_Event(int key, BOOL bTurnOn);
void Register_ConsoleCommands();

#ifdef _CONSOLE
/**************************
 * main
 *
 **************************/
int main()
{
    HINSTANCE hInstance = GetModuleHandleA(NULL);

#else
/**************************
 * WinMain
 *
 **************************/

int WINAPI WinMain (HINSTANCE hInstance,
                    HINSTANCE hPrevInstance,
                    LPSTR lpCmdLine,
                    int iCmdShow)
{
#endif // _CONSOLE
    WNDCLASS wc;
    HWND hWnd;  
    MSG msg;
    BOOL bQuit = FALSE;
	int width = 800;
	int height = 600;
    DWORD dwWindowStyle = WS_CAPTION | WS_POPUPWINDOW | WS_VISIBLE;
	
#ifndef _CONSOLE
	/* Open console */
	InitConsole();
#endif // !_CONSOLE
	
	/* Load settings */
	LoadSettings(&width, &height);

    /* register window class */
    wc.style = CS_OWNDC;
    wc.lpfnWndProc = WndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon (NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursor (NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH) GetStockObject (BLACK_BRUSH);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = "GLSample";
    RegisterClass (&wc);

    RECT rc;
    SetRect(&rc, 0, 0, width, height);
    AdjustWindowRect(&rc, dwWindowStyle, FALSE);

    /* create main window */
    hWnd = CreateWindow (
      "GLSample", "Game", 
        dwWindowStyle,
      0, 0, (rc.right - rc.left), (rc.bottom - rc.top),
      NULL, NULL, hInstance, NULL);

    Debug_Init();
	Debug_SetAdditionalOutput(ConsoleOutputFunction);

	DPrintf("Starting rendering device at window %ix%i\n", width, height);

	/* Start input device */
	input = new CInput();
	input->Init();

    /* start console */
    console.Init();
    Register_ConsoleCommands();

    /* Start renderer */
    renderer = new CRenderer();
    renderer->Init(hWnd);

	// #TODO: normal video mode setting
	renderer->SetViewport(0, 0, width, height);

	/* Start game */
	game = new CGame();
	game->Init();

    /* program main loop */
    while (!bQuit)
    {
        /* check for messages */
        if (PeekMessage (&msg, NULL, 0, 0, PM_REMOVE))
        {
            /* handle or dispatch messages */
            if (msg.message == WM_QUIT)
            {
                bQuit = TRUE;
            }
            else
            {
                TranslateMessage (&msg);
                DispatchMessage (&msg);
            }
        }
        else
        {
        	/* Input Device and Game update goes here */
        	
			timer.Update();

			input->Update();
        	
			game->Update();

            /* OpenGL animation code goes here */

			renderer->SetViewport(0, 0, width, height);
			
			renderer->BeginFrame();
			
			game->Render();

			console.Render();

			renderer->EndFrame();

            renderer->Present();
            
            Sleep (1);
        }
    }

	/* shutdown game */
	game->Shutdown();
	delete game; game = NULL;

    /* shutdown renderer */
    renderer->Shutdown();
    delete renderer; renderer = NULL;
    
    /* destroy input */
	input->Shutdown();
	delete input; input = NULL;

    Debug_Shutdown();

    /* destroy the window explicitly */
    DestroyWindow (hWnd);

    return msg.wParam;
}


/********************
 * Window Procedure
 *
 ********************/

LRESULT CALLBACK WndProc (HWND hWnd, UINT message,
                          WPARAM wParam, LPARAM lParam)
{

    switch (message)
    {
    case WM_CREATE:
        return 0;
    case WM_DESTROY:
        PostQuitMessage (0);
        return 0;


    case WM_KEYDOWN:
        switch (wParam)
        {
        case VK_ESCAPE:
            PostQuitMessage(0);
            return 0;
		}
		
        Key_Event((int)wParam, true);
		
        return 0;

	case WM_KEYUP:
        Key_Event((int)wParam, false);
		
		return 0;

    case WM_ACTIVATE:
        // reset all keys due losing focus
        if (input && wParam == WA_INACTIVE)
            input->Reset();

        return 0;

    default:
        return DefWindowProc (hWnd, message, wParam, lParam);
    }
}

/********************
 * Console Initialization
 *
 ********************/
 
void InitConsole()
{
	if (AllocConsole())
	{
        freopen("CONOUT$", "w", stdout);
        SetConsoleTitle("Console output");
        //SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_RED);  
    }
}

/********************
 * Settings Loading
 *
 ********************/

void LoadSettings(int* width, int* height)
{
	static char buf[256];
	FILE* f = fopen("data/settings.txt", "r");
	if (f)
	{
		while (feof(f) != EOF)
		{
			int ret = fscanf(f, "%s", buf);
			if (ret == EOF)
				break;
				
			if (strcmp(buf, "width") == 0)
			{
				int w = 800;
				fscanf(f, "%i", &w);
				*width = w;
			}
			else if (strcmp(buf, "height") == 0)
			{
				int h = 800;
				fscanf(f, "%i", &h);
				*height = h;
			}
		}
		
		fclose(f);
	}
}

/********************
 * Key Procedure
 *
 ********************/

void Key_Event(int key, BOOL bTurnOn)
{
    if( key == 0xC0 && bTurnOn && !console.IsToggled() )
    {
        console.SetStatus(true);
        return;
    }

    if( console.IsToggled() && bTurnOn )
    {
        console.OnEvent(key);
        return;
    }

    input->OnKeyAction(key, bTurnOn);
}

/********************
 * Engine console commands
 *
 ********************/

class CCmd_Resource_Dump : public IConsole_Command
{
public:
    CCmd_Resource_Dump() : IConsole_Command("dump") {}

	virtual void Execute( const TArray<CStr>& args )
    {
        g_pResourceManager->Dump();
    }
} cmd_resource_dump;

CCmd_Variable cmd_test("test","1");
CCmd_Variable r_show_stats("r_show_stats", "0");
void Register_ConsoleCommands()
{
    console.AddCommand(&cmd_resource_dump);
    console.AddCommand(&cmd_test);
	console.AddCommand(&r_show_stats);


	cmd_test.GetIntValue();
}