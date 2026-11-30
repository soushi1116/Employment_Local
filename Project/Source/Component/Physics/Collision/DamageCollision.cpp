#include "DxLib.h"
#include "DamageCollision.h"
#include "../../../MyMath/MyMath.h"
#include "../../../MyColor/MyColor.h"
#include "../../GameObject.h"
#include <algorithm>

DamageCollision::DamageCollision(GameObject* owner)
	: CollisionBase(owner)
	, m_SphereCollData {MyMath::VecZero(), 0.0f}
	, m_Active(false)
	, m_IsBoss(false)
	, m_Damage(0)
	, m_ParentIndex(0)
{

}

DamageCollision::~DamageCollision()
{

}

void DamageCollision::Draw()
{
	if (!m_Active) return;

	m_SphereCollData.pos = m_Pos;

	m_SphereCollData.pos = VAdd(m_SphereCollData.pos, m_PosOffset);

#ifdef _DEBUG
	DrawSphere3D(m_SphereCollData.pos, m_SphereCollData.radius, 16, COLOR_RED, COLOR_RED, false);
#endif

}