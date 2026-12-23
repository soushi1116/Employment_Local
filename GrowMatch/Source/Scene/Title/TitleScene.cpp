#include "DxLib.h"
#include <math.h>
#include "TitleScene.h"
#include "../SceneManager.h"
#include "../../GameObject/GameObject.h"
#include "../../Component/Renderer/SpriteRenderer.h"
#include "../../Input/Input.h"

constexpr int BLINK_SPEED = 5;
constexpr int PUSHED_BLINK_SPEED = 20;

const VECTOR BACK_GROUND_POS = VGet(800.0f, 450.0f, 0.0f);
const VECTOR TITLE_IMAGE_POS = VGet(800.0f, 400.0f, 0.0f);
const VECTOR PRESS_B_POS = VGet(800.0f, 750.0f, 0.0f);

TitleScene::TitleScene()
	: SceneBase()
{

}

TitleScene::~TitleScene()
{

}

void TitleScene::Init()
{
	std::shared_ptr<GameObject> backGroundObj = std::make_shared<GameObject>();
	std::shared_ptr<SpriteRenderer> backGroundRenderer = backGroundObj->AddComponent<SpriteRenderer>();
	backGroundObj->SetPos(BACK_GROUND_POS);
	backGroundRenderer->LoadHandle("../Data/BackGround/BackGround_Black.png");

	std::shared_ptr<GameObject> titleImageObj = std::make_shared<GameObject>();
	std::shared_ptr<SpriteRenderer> titleImageRenderer = titleImageObj->AddComponent<SpriteRenderer>();
	titleImageObj->SetPos(TITLE_IMAGE_POS);
	titleImageRenderer->LoadHandle("../Data/UI/TitleScene/TitleImage.png");

	std::shared_ptr<GameObject> pressBObj = std::make_shared<GameObject>();
	std::shared_ptr<SpriteRenderer> pressBRenderer = pressBObj->AddComponent<SpriteRenderer>();
	pressBObj->SetPos(PRESS_B_POS);
	pressBRenderer->LoadHandle("../Data/UI/TitleScene/Press_B_Button.png");

	m_GameObjects.push_back(backGroundObj);
	m_GameObjects.push_back(titleImageObj);
	m_GameObjects.push_back(pressBObj);
}

void TitleScene::Load()
{
	
}

void TitleScene::Start()
{
	SceneBase::Start();
}

void TitleScene::Step()
{
	
}

void TitleScene::Update()
{
	SceneBase::Update();

	if (Input::IsTriggerButton(Input::BUTTON_B))
	{
		SceneManager::GetInstance()->ChangeScene(SCENE_HOME);
	}
}

void TitleScene::Draw()
{
	SceneBase::Draw();
}

void TitleScene::Fin()
{
	SceneBase::Fin();
}