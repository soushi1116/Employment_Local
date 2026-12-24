#include "DxLib.h"
#include <math.h>
#include "DebugScene.h"
#include "../SceneManager.h"
#include "../../GameObject/GameObject.h"
#include "../../Component/Renderer/SpriteRenderer.h"
#include "../../Component/Renderer/ModelRenderer.h"
#include "../../Component/Camera/DebugCamera.h"
#include "../../Input/Input.h"
#include "../../MyLibrary/MyMath/MyMath.h"

constexpr int BLINK_SPEED = 5;
constexpr int PUSHED_BLINK_SPEED = 20;

const VECTOR BACK_GROUND_POS = VGet(800.0f, 450.0f, 0.0f);
const VECTOR TITLE_IMAGE_POS = VGet(800.0f, 400.0f, 0.0f);
const VECTOR PRESS_B_POS = VGet(800.0f, 750.0f, 0.0f);

DebugScene::DebugScene()
	: SceneBase()
{

}

DebugScene::~DebugScene()
{

}

void DebugScene::Init()
{
	// ステージ
	std::shared_ptr<GameObject> stageObj = std::make_shared<GameObject>();

	std::shared_ptr<ModelRenderer> stageModel = stageObj->AddComponent<ModelRenderer>();
	stageModel->LoadHandle("../Data/Map/Factory/Factory.x");
	stageObj->SetPos(MyMath::VecZero());

	// カメラ
	std::shared_ptr<GameObject> cameraObj = std::make_shared<GameObject>();

	std::shared_ptr<DebugCamera> camera = cameraObj->AddComponent<DebugCamera>();
	cameraObj->SetPos(MyMath::VecZero());
	cameraObj->Start();

	m_GameObjects.push_back(stageObj);
	m_GameObjects.push_back(cameraObj);
}

void DebugScene::Load()
{

}

void DebugScene::Start()
{
	SceneBase::Start();
}

void DebugScene::Step()
{

}

void DebugScene::Update()
{
	SceneBase::Update();
}

void DebugScene::Draw()
{
	SceneBase::Draw();
}

void DebugScene::Fin()
{
	SceneBase::Fin();
}