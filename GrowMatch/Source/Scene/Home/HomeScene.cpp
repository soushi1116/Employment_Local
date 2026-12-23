#include "DxLib.h"
#include <math.h>
#include "HomeScene.h"
#include "../SceneManager.h"
#include "../../GameObject/GameObject.h"
#include "../../Component/Renderer/SpriteRenderer.h"
#include "../../Component/UI/Button.h"
#include "../../Component/UI/ButtonGroup.h"

constexpr int BLINK_SPEED = 5;
constexpr int PUSHED_BLINK_SPEED = 20;

const VECTOR BACK_GROUND_POS = VGet(800.0f, 450.0f, 0.0f);
const VECTOR HOME_IMAGE_POS = VGet(800.0f, 250.0f, 0.0f);
const VECTOR BATTLE_BUTTON_POS = VGet(500.0f, 600.0f, 0.0f);
const VECTOR OPTION_BUTTON_POS = VGet(1100.0f, 600.0f, 0.0f);

HomeScene::HomeScene()
	: SceneBase()
{

}

HomeScene::~HomeScene()
{

}

void HomeScene::Init()
{
	// バックグラウンド
	std::shared_ptr<GameObject> backGroundObj = std::make_shared<GameObject>();

	std::shared_ptr<SpriteRenderer> backGroundRenderer = backGroundObj->AddComponent<SpriteRenderer>();
	backGroundObj->SetPos(BACK_GROUND_POS);
	backGroundRenderer->LoadHandle("../Data/BackGround/BackGround_Black.png");

	// "Home"のテキストイメージ
	std::shared_ptr<GameObject> homeImageObj = std::make_shared<GameObject>();

	std::shared_ptr<SpriteRenderer> homeImageRenderer = homeImageObj->AddComponent<SpriteRenderer>();
	homeImageObj->SetPos(HOME_IMAGE_POS);
	homeImageRenderer->LoadHandle("../Data/UI/HomeScene/Home.png");

	// バトルボタン
	std::shared_ptr<GameObject> battleButtonObj = std::make_shared<GameObject>();

	std::shared_ptr<SpriteRenderer> battleButtonRenderer = battleButtonObj->AddComponent<SpriteRenderer>();
	battleButtonObj->SetPos(BATTLE_BUTTON_POS);
	battleButtonRenderer->LoadHandle("../Data/UI/HomeScene/Battle.png");

	std::shared_ptr<Button>	battleButton = battleButtonObj->AddComponent<Button>();
	battleButton->SetIndex(0, 0);
	battleButton->SetType(BUTTON_BATTLE);

	// 設定ボタン
	std::shared_ptr<GameObject> optionButtonObj = std::make_shared<GameObject>();

	std::shared_ptr<SpriteRenderer> optionButtonRenderer = optionButtonObj->AddComponent<SpriteRenderer>();
	optionButtonObj->SetPos(OPTION_BUTTON_POS);
	optionButtonRenderer->LoadHandle("../Data/UI/HomeScene/Option.png");

	std::shared_ptr<Button>	optionButton = optionButtonObj->AddComponent<Button>();
	optionButton->SetIndex(1, 0);
	optionButton->SetType(BUTTON_OPTION);

	// ボタングループ
	std::shared_ptr<GameObject> buttonGroupObj = std::make_shared<GameObject>();
	std::shared_ptr<ButtonGroup> buttonGroup = battleButtonObj->AddComponent<ButtonGroup>();
	buttonGroup->SetTotalIndex(1, 0);
	buttonGroup->AddButton(battleButton);
	buttonGroup->AddButton(optionButton);
	buttonGroup->Start();

	m_GameObjects.push_back(backGroundObj);
	m_GameObjects.push_back(homeImageObj);
	m_GameObjects.push_back(battleButtonObj);
	m_GameObjects.push_back(optionButtonObj);
}

void HomeScene::Load()
{

}

void HomeScene::Start()
{
	SceneBase::Start();
}

void HomeScene::Step()
{

}

void HomeScene::Update()
{
	SceneBase::Update();
}

void HomeScene::Draw()
{
	SceneBase::Draw();
}

void HomeScene::Fin()
{
	SceneBase::Fin();
}