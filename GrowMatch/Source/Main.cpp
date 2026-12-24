#include "DxLib.h"
#include "GameObject/GameObject.h"
#include "EffekseerForDXLib.h"
#include "Input/Input.h"
#include "Scene/SceneManager.h"

const int SCREEN_WIDTH = 1600;
const int SCREEN_HEIGHT = 900;

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR IpCmdLine, _In_ int nShowCmd)
{
	ChangeWindowMode(TRUE);

	SetGraphMode(SCREEN_WIDTH, SCREEN_HEIGHT, 32);

	SetWindowSize(SCREEN_WIDTH, SCREEN_HEIGHT);

	if (DxLib_Init() == -1)
	{
		return -1;
	}

	Input::Init();

	// SceneManager生成、初期化
	SceneManager::CreateInstance();
	SceneManager* sceneManager = SceneManager::GetInstance();
	sceneManager->Init();

	SetDrawScreen(DX_SCREEN_BACK);

	SetUseZBuffer3D(TRUE);
	SetWriteZBuffer3D(TRUE);

	while (ProcessMessage() >= 0)
	{
		Sleep(1);

		ClearDrawScreen();

		Input::Update();

		Effekseer_Sync3DSetting();

		sceneManager->Update();

		UpdateEffekseer3D();

		DrawEffekseer3D();

		if (CheckHitKey(KEY_INPUT_ESCAPE)) break;

		ScreenFlip();
	}

	SceneManager::DeleteInstance();

	Effkseer_End();

	DxLib::DxLib_End();

	return 0;
}