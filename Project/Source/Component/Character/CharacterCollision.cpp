#include "CharacterCollision.h"
#include "../../MyMath/MyMath.h"
#include "../AllComponents.h"
#include "../../Sound/SoundManager.h"
#include "../../Managers/MissionManager/MissionManager.h"
#include "../GameObject.h"

namespace CharacterCollision
{
	void CollisionStage(CharacterContext::SharedMembers sharedPtrs, int stageCollisionHandle)
	{
		VECTOR collisionPos = sharedPtrs.physics3DShared->GetCollision<SphereCollision>()->GetPos(); // ÉRÉäÉWÉáÉìÇÃà íu
		float collisionRadius = sharedPtrs.physics3DShared->GetCollision<SphereCollision>()->GetSphereCollData().radius;

		VECTOR pushBackVec = MyMath::VecZero();

		bool onFloor = false;

		MV1_COLL_RESULT_POLY_DIM hitResult = MV1CollCheck_Sphere(stageCollisionHandle, -1, collisionPos, collisionRadius);

		for (int i = 0; i < hitResult.HitNum; i++)
		{
			MV1_COLL_RESULT_POLY polygon = hitResult.Dim[i];

			VECTOR centerToHitPos = MyMath::VecCreate(collisionPos, polygon.HitPosition);
			float distance = VSize(centerToHitPos);
			float pushBack = collisionRadius - distance;

			if (polygon.Normal.y > 0.1f)
			{
				float heightDiff = polygon.HitPosition.y - collisionPos.y;

				// çÇÇ≥Ç™Ç†ÇÈÇ‡ÇÃÇÕñ≥éã
				if (heightDiff < -1.0f)
				{
					if (pushBack > pushBackVec.y)
					{
						pushBackVec.y = pushBack;
					}

					onFloor = true;
				}
			}
			else
			{
				pushBackVec = VScale(polygon.Normal, pushBack);
				sharedPtrs.physics3DShared->AddPushBack(pushBackVec);
			}
		}

		sharedPtrs.physics3DShared->SetUseGravity(!onFloor);

		MV1CollResultPolyDimTerminate(hitResult);
	}

	void CollisionItem(CharacterContext::SharedMembers sharedPtrs, std::shared_ptr<GameObject> itemObj)
	{
		auto itemCmp = itemObj->GetComponent<ItemBase>();

		switch (itemCmp->GetType())
		{
		case COIN:
		{
			std::shared_ptr<Coin> coinCmp = std::dynamic_pointer_cast<Coin>(itemCmp);
			sharedPtrs.parameterShared->AddSuperAttackPoint(coinCmp->GetRewardPoint());
			SoundManager::GetInstance()->GetSound()->PlaySE(SE_GET_COIN);
			break;
		}
		case MISSION:
			MissionManager::GetInstance()->CreateMission();
			break;
		default:
			break;
		}
	}

	void CollisionGimmick(CharacterContext::SharedMembers sharedPtrs, std::shared_ptr<GameObject> gimmickObj)
	{
		auto gimmickCmp = gimmickObj->GetComponent<GimmickBase>();
		GimmickType type = gimmickCmp->GetType();

		switch (type)
		{
		case GIMMICK_TYPE_CONVEYOR:
		{
			auto conveyor = std::dynamic_pointer_cast<Conveyor>(gimmickCmp);
			VECTOR conveyorDir = conveyor->GetDirection();
			sharedPtrs.physics3DShared->AddMove(VScale(conveyorDir, CONVEYOR_MOVE_SPEED));
			break;
		}
		case GIMMICK_TYPE_MAX:
			break;
		case GIMMICK_TYPE_NONE:
			break;
		default:
			break;
		}
	}
}