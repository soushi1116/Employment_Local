#include "DxLib.h"
#include <math.h>
#include "DebugScene.h"
#include "../SceneManager.h"
#include "../../GameObject/GameObject.h"
#include "../../Component/Renderer/SpriteRenderer.h"
#include "../../Component/Renderer/ModelRenderer.h"
#include "../../Component/Camera/DebugCamera.h"
#include "../../Component//Camera/CharacterCamera.h"
#include "../../Component/Character/CharacterMove/CharacterMove.h"
#include "../../Component/Gravity/Gravity.h"
#include "../../Component/Collision/MeshCollision.h"
#include "../../Component/Collision/SphereCollision.h"
#include "../../Input/Input.h"
#include "../../MyLibrary/MyMath/MyMath.h"
#include "../../Component/Collision/CollisionManager.h"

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
	CollisionManager::CreateInstance();
	CollisionManager* collisionManager = CollisionManager::GetInstance();

	// ステージ
	std::shared_ptr<GameObject> stageObj = std::make_shared<GameObject>();

	std::shared_ptr<ModelRenderer> stageModel = stageObj->AddComponent<ModelRenderer>();
	stageModel->LoadHandle("../Data/Map/Factory/Factory.x");
	stageObj->SetPos(MyMath::VecZero());

	std::shared_ptr<MeshCollision> stageCollision = stageObj->AddComponent<MeshCollision>();
	stageCollision->LoadCollisionHandle("../Data/Map/Factory/FactoryCollision.x");
	collisionManager->AddStageCollision(stageCollision);

	// ナイト
	std::shared_ptr<GameObject> knightObj = std::make_shared<GameObject>();

	std::shared_ptr<ModelRenderer> knightModel = knightObj->AddComponent<ModelRenderer>();
	knightModel->LoadHandle("../Data/Character/Knight.x");
	knightModel->SetTexture("../Data/Character/Knight_diffuse.png");
	knightObj->SetPos(MyMath::VecY(100.0f));
	knightModel->SetModelScale(MyMath::VecSame(10.0f));

	std::shared_ptr<CharacterMove> knightMove = knightObj->AddComponent<CharacterMove>();

	std::shared_ptr<Gravity> knightGravity = knightObj->AddComponent<Gravity>();
	knightGravity->SetGravity(-0.01f);

	std::shared_ptr<SphereCollision> knightCollision = knightObj->AddComponent<SphereCollision>();
	knightCollision->SetRadiusOffset(20.0f);
	knightCollision->Start();

	collisionManager->AddCharacterCollision(knightCollision);

	// カメラ
	std::shared_ptr<GameObject> cameraObj = std::make_shared<GameObject>();

	std::shared_ptr<CharacterCamera> camera = cameraObj->AddComponent<CharacterCamera>();
	cameraObj->SetPos(MyMath::VecZero());
	cameraObj->Start();
	camera->SetTargetObj(knightObj);

	m_GameObjects.push_back(stageObj);
	m_GameObjects.push_back(knightObj);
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

	CollisionManager::GetInstance()->Update();

	SceneBase::LateUpdate();
}

void DebugScene::Draw()
{
	SceneBase::Draw();
}

void DebugScene::Fin()
{
	SceneBase::Fin();
}