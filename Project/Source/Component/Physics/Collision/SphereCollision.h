#pragma once

#include "DxLib.h"
#include "../../../MyMath/MyMath.h"
#include "CollisionBase.h"

class SphereCollision : public CollisionBase
{
public:
	SphereCollision(GameObject* owner);
	~SphereCollision();

	void Draw() override;

	SphereCollData GetSphereCollData() const { return m_SphereCollData; }

private:
	SphereCollData m_SphereCollData;

};

