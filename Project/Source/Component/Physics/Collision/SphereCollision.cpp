#include "DxLib.h"
#include "SphereCollision.h"
#include "../../../MyMath/MyMath.h"
#include "../../../MyColor/MyColor.h"
#include "../../GameObject.h"
#include <algorithm>

SphereCollision::SphereCollision(GameObject* owner) 
	: CollisionBase(owner)
	, m_SphereCollData{ MyMath::VecZero(), 0.0f }
{
	
}

SphereCollision::~SphereCollision()
{

}

void SphereCollision::Draw()
{
	m_SphereCollData.radius = (std::max)({ m_Size.x, m_Size.y, m_Size.z }) / 2.0f;

	m_SphereCollData.pos = m_Pos;

	m_SphereCollData.pos = VAdd(m_SphereCollData.pos, m_PosOffset);
	
#ifdef _DEBUG
	DrawSphere3D(m_Pos, m_SphereCollData.radius, 16, COLOR_WHITE, COLOR_WHITE, false);
#endif

	
}