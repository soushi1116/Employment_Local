#include "DxLib.h"
#include <math.h>
#include "OptionScene.h"
#include "../SceneManager.h"
#include "../../GameObject/GameObject.h"
#include "../../Component/Renderer/SpriteRenderer.h"
#include "../../Input/Input.h"

constexpr int BLINK_SPEED = 5;
constexpr int PUSHED_BLINK_SPEED = 20;

const VECTOR BACK_GROUND_POS = VGet(800.0f, 450.0f, 0.0f);
const VECTOR TITLE_IMAGE_POS = VGet(800.0f, 400.0f, 0.0f);
const VECTOR PRESS_B_POS = VGet(800.0f, 750.0f, 0.0f);

OptionScene::OptionScene()
	: SceneBase()
{

}

OptionScene::~OptionScene()
{

}

void OptionScene::Init()
{
	std::shared_ptr<GameObject> backGroundObj = std::make_shared<GameObject>();
	std::shared_ptr<SpriteRenderer> backGroundRenderer = backGroundObj->AddComponent<SpriteRenderer>();
	backGroundObj->SetPos(BACK_GROUND_POS);
	backGroundRenderer->LoadHandle("../Data/BackGround/BackGround_Black.png");

	m_GameObjects.push_back(backGroundObj);
}

void OptionScene::Load()
{

}

void OptionScene::Start()
{
	SceneBase::Start();
}

void OptionScene::Step()
{

}

void OptionScene::Update()
{
	SceneBase::Update();

	if (Input::IsTriggerButton(Input::BUTTON_A))
	{
		SceneManager::GetInstance()->ChangeScene(SCENE_HOME);
	}
}

void OptionScene::Draw()
{
	SceneBase::Draw();
}

void OptionScene::Fin()
{
	SceneBase::Fin();
}