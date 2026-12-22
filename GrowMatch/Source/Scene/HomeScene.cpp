#include "DxLib.h"
#include <math.h>
#include "HomeScene.h"
#include "SceneManager.h"
#include "../GameObject/GameObject.h"
#include "../Component/Renderer/SpriteRenderer.h"

constexpr int BLINK_SPEED = 5;
constexpr int PUSHED_BLINK_SPEED = 20;

const VECTOR BACK_GROUND_POS = VGet(800.0f, 450.0f, 0.0f);
const VECTOR HOME_IMAGE_POS = VGet(800.0f, 300.0f, 0.0f);

HomeScene::HomeScene()
	: SceneBase()
{

}

HomeScene::~HomeScene()
{

}

void HomeScene::Init()
{
	std::shared_ptr<GameObject> backGround = std::make_shared<GameObject>();
	std::shared_ptr<SpriteRenderer> backGroundRenderer = backGround->AddComponent<SpriteRenderer>();
	backGround->SetPos(BACK_GROUND_POS);
	backGroundRenderer->LoadHandle("../Data/BackGround/BackGround_Black.png");

	std::shared_ptr<GameObject> homeImage = std::make_shared<GameObject>();
	std::shared_ptr<SpriteRenderer> homeImageRenderer = homeImage->AddComponent<SpriteRenderer>();
	homeImage->SetPos(HOME_IMAGE_POS);
	homeImageRenderer->LoadHandle("../Data/UI/HomeScene/Home.png");


	m_GameObjects.push_back(backGround);
	m_GameObjects.push_back(homeImage);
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