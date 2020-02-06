#include "GamePCH.h"
#include "Game.h"
#include "wtypes.h"

using namespace fw;


void GetDesktopResolution(int& width, int& height)
{
    RECT desktop;

    const HWND hDesktop = GetDesktopWindow();

    GetWindowRect(hDesktop, &desktop);

    width = desktop.right;
    height = desktop.bottom;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    Framework* pFramework = new Framework();
    GameCore* pGame = new Game( pFramework );

    GetDesktopResolution(ScreenSizeWidth, ScreenSizeHeight);

    ScreenSizeWidth /= 1.5;
    ScreenSizeHeight /= 1.5;
    
    pFramework->Init(ScreenSizeWidth, ScreenSizeHeight);
    pFramework->Run( pGame );
    pFramework->Shutdown();

    delete pGame;
    delete pFramework;

    MyMemory_ValidateAllocations( true );
}
