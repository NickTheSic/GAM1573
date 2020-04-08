#include "GamePCH.h"
#include "Game.h"
#include "wtypes.h"

using namespace fw;


static void GetDesktopResolution(int& width, int& height)
{
    RECT desktop;

    const HWND hDesktop = GetDesktopWindow();

    GetWindowRect(hDesktop, &desktop);

    width = desktop.right;
    height = desktop.bottom;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow){
    Framework* spFramework = new Framework();
    GameCore* pGame = new Game( spFramework );

    GetDesktopResolution(ScreenSizeWidth, ScreenSizeHeight);

    ScreenSizeWidth /= 1.2f;
    ScreenSizeHeight /= 1.2f;

    TODO("I wanted a perfect Square")
    spFramework->Init(ScreenSizeHeight, ScreenSizeHeight);
    spFramework->Run( pGame );
    spFramework->Shutdown();

    delete pGame;
    delete spFramework;

    MyMemory_ValidateAllocations( true );
}
