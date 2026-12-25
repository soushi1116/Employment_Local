#include "CollisionManager.h"
#include "MeshCollision.h"
#include "SphereCollision.h"
#include "CollisionFunction.h"
#include "../../GameObject/GameObject.h"
#include "../Gravity/Gravity.h"
#include "../../MyLibrary/MyMath/MyMath.h"

CollisionManager::CollisionManager()
{

}

CollisionManager::~CollisionManager()
{

}

void CollisionManager::Update()
{
	for (std::weak_ptr<MeshCollision> stageCollision : m_StageCollisions)
	{
		std::shared_ptr<MeshCollision> stageShared = stageCollision.lock();

		if (!stageShared) continue;

		for (std::weak_ptr<SphereCollision> characterCollision : m_CharacterCollisions)
		{
			std::shared_ptr<SphereCollision> characterShared = characterCollision.lock();

			if (!characterShared) continue;

			VECTOR pushBack = CollisionFunction::CollisionCharacterStage(characterShared, stageShared);

			if (!MyMath::IsVecZero(pushBack))
			{
				GameObject* owner = characterShared->GetOwner();
				owner->AddMove(pushBack);
				owner->GetComponent<Gravity>()->SetRanding(true);
			}
		}
	}
}