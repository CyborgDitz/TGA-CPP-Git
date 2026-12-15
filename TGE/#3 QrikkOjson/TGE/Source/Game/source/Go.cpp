#include "GameWorld.h"
#include "CommonUtilities/pch.h"
#include <tge/input/InputManager.h>
#include <tge/scene/Scene.h>
#include <tge/scene/SceneSerialize.h>
#include <tge/settings/settings.h>
#include <tge/log/Log.h>
#include <tge/application.h>
#include <tge/text/text.h>
#include "tge/graphics/GraphicsEngine.h"
Tga::InputManager* globalInputManager;
using namespace CommonUtilities;
LRESULT WinProc([[maybe_unused]]HWND hWnd, UINT message, [[maybe_unused]]WPARAM wParam, [[maybe_unused]]LPARAM lParam)
{
	switch (message)
	{
		// this message is read when the window is closed
	case WM_DESTROY:
	{
		// close the application entirely
		PostQuitMessage(0);
		return 0;
	}
	}
	globalInputManager->UpdateEvents(message, wParam, lParam);

	return 0;
}

namespace Tga
{
	void EnsureScenePropertiesAreLoaded();
	void EnsureBasePropertiesAreLoaded();

	void EnsureStaticInitializedTypesAreLoaded()
	{
		EnsureScenePropertiesAreLoaded();
		EnsureBasePropertiesAreLoaded();
	}
}


void Go()
{

	Tga::EnsureStaticInitializedTypesAreLoaded();

	Tga::LoadSettings(TGE_PROJECT_SETTINGS_FILE);

	Tga::ApplicationConfiguration& cfg = Tga::Settings::GetApplicationConfiguration();

	cfg.winProcCallback = [](HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {return WinProc(hWnd, message, wParam, lParam); };
#ifdef _DEBUG
	cfg.activateDebugSystems = Tga::DebugFeature::Fps | Tga::DebugFeature::Mem | Tga::DebugFeature::Filewatcher | Tga::DebugFeature::Cpu | Tga::DebugFeature::Drawcalls | Tga::DebugFeature::OptimizeWarnings | Tga::DebugFeature::Log;
#else
	cfg.activateDebugSystems = Tga::DebugFeature::Filewatcher;
#endif

	if (!Tga::Application::Start() || !Tga::GraphicsEngine::Start())
	{
		ERROR_PRINT("Fatal error! Engine could not start!");
		system("pause");
		return;
	}

	{
		GameWorld gameWorld;
		gameWorld.Init();
		Timer timer;

		Tga::Application& application = *Tga::Application::GetInstance();
		Tga::GraphicsEngine& graphicsEngine = *Tga::GraphicsEngine::GetInstance();
		globalInputManager = new Tga::InputManager(*application.GetHWND());
		timer.Update();

		while (application.BeginFrame() && graphicsEngine.BeginFrame())
		{
			globalInputManager->Update();
			gameWorld.Update(timer.GetDeltaTime(), *globalInputManager);
			timer.Update();
			gameWorld.Render();
			

			graphicsEngine.EndFrame();
			application.EndFrame();
			
		}
	}

	Tga::GraphicsEngine::GetInstance()->Shutdown();
	Tga::Application::GetInstance()->Shutdown();
}

