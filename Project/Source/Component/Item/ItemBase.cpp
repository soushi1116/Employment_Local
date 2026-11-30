#include "ItemBase.h"
#include "../GameObject.h"
#include "../Component.h"

constexpr float ITEM_ROT_SPEED = DX_PI_F / 120.0f;

ItemBase::ItemBase(GameObject* owner)
	: Component(owner)
	, m_Type(ITEM_TYPE_NONE)
{

}

ItemBase::~ItemBase()
{

}

void ItemBase::Start()
{
	m_Physics = m_Owner->GetComponent<Physics3D>();
}

void ItemBase::Update()
{
	if (auto physicsShared = m_Physics.lock())
	{
		float newAngleY = physicsShared->GetDirAngleY() + ITEM_ROT_SPEED;
		physicsShared->SetDirAngleY(newAngleY);
	}
}

void ItemBase::CollisionStage(int stageCollisionHandle)
{
	auto physicsShared = m_Physics.lock();

	if (!physicsShared) return;

	VECTOR collisionPos = physicsShared->GetCollision<SphereCollision>()->GetPos(); // ƒRƒŠƒWƒ‡ƒ“‚ÌˆÊ’u
	float collisionRadius = physicsShared->GetCollision<SphereCollision>()->GetSphereCollData().radius;

	VECTOR pushBackVec = MyMath::VecZero();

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

			if (pushBack > pushBackVec.y)
			{
				pushBackVec.y = pushBack;
			}
		}
		else
		{
			pushBackVec = VScale(polygon.Normal, pushBack);
			physicsShared->AddPushBack(pushBackVec);
		}
	}

	MV1CollResultPolyDimTerminate(hitResult);
}