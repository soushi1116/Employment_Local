#pragma once
#include "CharacterMove.h"
#include <memory>

namespace CharacterCollision
{
	void CollisionStage(CharacterContext::SharedMembers sharedPtrs, int stageCollisionHandle);

	void CollisionItem(CharacterContext::SharedMembers sharedPtrs, std::shared_ptr<GameObject> itemObj);

	void CollisionGimmick(CharacterContext::SharedMembers sharedPtrs, std::shared_ptr<GameObject> gimmickObj);
}
