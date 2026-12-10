#include "CollisionManager.h"
#include "../CharacterManager/CharacterManager.h"
#include "../MapManager/MapManager.h"
#include "../ItemManager/ItemManager.h"
#include "../BulletManager/BulletManager.h"
#include "../CameraManager/CameraManager.h"
#include "../../Scene/SceneManager.h"
#include "../../Component/AllComponents.h"

CollisionManager* CollisionManager::m_Instance = nullptr;

CollisionManager::CollisionManager()
{

}

CollisionManager::~CollisionManager()
{

}

void CollisionManager::CheckCollision()
{
	CheckCharacterStage();

	CheckCharacterCharacter();

	CheckCharacterDamage();

	CheckCharacterItem();

	CheckCharacterGimmick();

	CheckItemStage();
}

void CollisionManager::CheckCharacterStage()
{
	SceneBase* nowScene = SceneManager::GetInstance()->GetNowScene();

	std::shared_ptr<GameObject> stage = nowScene->GetOneGameObjectByTag(TAG_STAGE);
	std::vector<std::shared_ptr<GameObject>> characters = nowScene->GetGameObjectsByTag(TAG_CHARACTER);

	if (stage == nullptr) return;

	int stageCollisionHandle = stage->GetComponent<Physics3D>()->GetCollision<MeshCollision>()->GetCollisionHandle();

	for (const auto& character : characters)
	{
		character->GetComponent<CharacterMove>()->CollisionStage(stageCollisionHandle);
	}
}

void CollisionManager::CheckCharacterCharacter()
{
	SceneBase* nowScene = SceneManager::GetInstance()->GetNowScene();

	std::vector<std::shared_ptr<GameObject>> characters = nowScene->GetGameObjectsByTag(TAG_CHARACTER);

	for (const auto& thisCharacter : characters)
	{
		std::shared_ptr<CharacterParameter> thisParam = thisCharacter->GetComponent<CharacterParameter>();
		if (thisParam->IsBoss()) continue;
		
		const auto& thisColl = thisCharacter->GetComponent<Physics3D>()->GetCollision<SphereCollision>()->GetSphereCollData();

		for (const auto& targetCharacter : characters)
		{
			if (thisCharacter == targetCharacter) continue;

			const auto& targetColl = targetCharacter->GetComponent<Physics3D>()->GetCollision<SphereCollision>()->GetSphereCollData();

			SphereSphereResult result = CollisionSphereSphere(thisColl, targetColl);

			if (result.hitFlg)
			{
				thisCharacter->GetComponent<CharacterMove>()->CollisionCharacter(result.pushBack);
			}
		}
	}
}

void CollisionManager::CheckCharacterDamage()
{
	SceneBase* nowScene = SceneManager::GetInstance()->GetNowScene();

	std::vector<std::shared_ptr<GameObject>> characters = nowScene->GetGameObjectsByTag(TAG_CHARACTER);

	for (const auto& character : characters)
	{
		const auto& characterColl = character->GetComponent<Physics3D>()->GetCollision<SphereCollision>()->GetSphereCollData();

		for (const auto& damageCollision : m_DamageCollisions)
		{
			if (!damageCollision->IsActive()) continue;

			if (character->GetComponent<CharacterParameter>()->IsBoss() == damageCollision->IsBoss()) continue;

			if (damageCollision->AlreadyHit(character->GetComponent<CharacterParameter>()->GetIndex())) continue;

			SphereSphereResult result = CollisionSphereSphere(characterColl, damageCollision->GetDamageCollData());

			if (result.hitFlg)
			{
				character->GetComponent<CharacterMove>()->CollisionDamage(damageCollision);
			}
		}
	}
}

void CollisionManager::CheckCharacterItem()
{
	SceneBase* nowScene = SceneManager::GetInstance()->GetNowScene();

	std::vector<std::shared_ptr<GameObject>> characters = nowScene->GetGameObjectsByTag(TAG_CHARACTER);
	std::vector<std::shared_ptr<GameObject>> items = nowScene->GetGameObjectsByTag(TAG_ITEM);

	for (const auto& character : characters)
	{
		if (character->GetComponent<CharacterParameter>()->IsBoss()) continue;

		auto characterColl = character->GetComponent<Physics3D>()->GetCollision<SphereCollision>()->GetSphereCollData();

		for (const auto& item : items)
		{
			if (!item->IsActive()) continue;

			auto itemColl = item->GetComponent<Physics3D>()->GetCollision<SphereCollision>()->GetSphereCollData();

			SphereSphereResult result = CollisionSphereSphere(characterColl, itemColl);

			if (result.hitFlg)
			{
				character->GetComponent<CharacterMove>()->CollisionItem(item);
				item->SetActive(false);
			}
		}
	}
}

void CollisionManager::CheckCharacterGimmick()
{
	SceneBase* nowScene = SceneManager::GetInstance()->GetNowScene();

	std::vector<std::shared_ptr<GameObject>> characters = nowScene->GetGameObjectsByTag(TAG_CHARACTER);
	std::vector<std::shared_ptr<GameObject>> gimmicks = nowScene->GetGameObjectsByTag(TAG_GIMMICK);

	for (auto& character : characters)
	{
		if (character->GetComponent<CharacterParameter>()->IsBoss()) continue;

		VECTOR characterPos = character->GetComponent<Physics3D>()->GetPos();

		for (auto& gimmick : gimmicks)
		{
			auto gimmickCollData = gimmick->GetComponent<Physics3D>()->GetCollision<BoxCollision>();

			if (CollisionPointArea(characterPos, gimmickCollData))
			{
				character->GetComponent<CharacterMove>()->CollisionGimmick(gimmick);
			}
		}
	}
}

void CollisionManager::CheckItemStage()
{
	SceneBase* nowScene = SceneManager::GetInstance()->GetNowScene();

	std::shared_ptr<GameObject> stage = nowScene->GetOneGameObjectByTag(TAG_STAGE);
	std::vector<std::shared_ptr<GameObject>> items = nowScene->GetGameObjectsByTag(TAG_ITEM);

	if (stage == nullptr) return;

	int stageCollisionHandle = stage->GetComponent<Physics3D>()->GetCollision<MeshCollision>()->GetCollisionHandle();

	for (const auto& item : items)
	{
		item->GetComponent<ItemBase>()->CollisionStage(stageCollisionHandle);
	}
}

/// <summary>
/// XZ平面と点のコリジョン判定
/// </summary>
/// <param name="pos">点の座標</param>
/// <param name="box">ボックスコリジョンデータ</param>
/// <returns>衝突しているか</returns>
bool CollisionManager::CollisionPointArea(VECTOR pos, std::shared_ptr<BoxCollision> box)
{
	VECTOR minPos = box->GetBoxCollData().minPos;
	VECTOR maxPos = box->GetBoxCollData().maxPos;

	if (minPos.x <= pos.x && pos.x <= maxPos.x)
	{
		if (minPos.z <= pos.z && pos.z <= maxPos.z)
		{
			return true;
		}
	}

	return false;
}

/// <summary>
/// 球形同士のコリジョン判定
/// </summary>
/// <param name="thisColl">自身のコリジョン</param>
/// <param name="targetColl">相手のコリジョン</param>
/// <returns>衝突フラグと押し戻しベクトル</returns>
CollisionManager::SphereSphereResult CollisionManager::CollisionSphereSphere(CollisionBase::SphereCollData thisColl, CollisionBase::SphereCollData targetColl)
{
	SphereSphereResult result = {false, MyMath::VecZero()};

	VECTOR thisCollPos = thisColl.pos;
	float thisCollRadius = thisColl.radius;

	VECTOR targetCollPos = targetColl.pos;
	float targetCollRadius = targetColl.radius;

	VECTOR thisToTarget = MyMath::VecCreate(thisCollPos, targetCollPos);
	float distance = VSize(thisToTarget);
	float radiusSum = thisCollRadius + targetCollRadius;

	if (distance < radiusSum)
	{
		result.hitFlg = true;

		VECTOR thisToTargetXZ = thisToTarget;
		thisToTargetXZ.y = 0.0f;

		VECTOR pushBackDir = VScale(VNorm(thisToTargetXZ), -1.0f);
		result.pushBack = VScale(pushBackDir, (radiusSum - distance));
	}

	return result;
}