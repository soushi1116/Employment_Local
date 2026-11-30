#include "DxLib.h"
#include "BoxCollision.h"
#include "../../../MyMath/MyMath.h"
#include "../../../MyColor/MyColor.h"
#include "../../GameObject.h"
#include <algorithm>

BoxCollision::BoxCollision(GameObject* owner)
	: CollisionBase(owner)
	, m_BoxCollData{ MyMath::VecZero(), MyMath::VecZero()}
{

}

BoxCollision::~BoxCollision()
{

}

void BoxCollision::Draw()
{
	m_BoxCollData.minPos = VAdd(m_Pos, VScale(m_Size, -0.5f));
	m_BoxCollData.maxPos = VAdd(m_Pos, VScale(m_Size, 0.5f));

#ifdef _DEBUG
	DrawCube3D(m_BoxCollData.minPos, m_BoxCollData.maxPos, COLOR_WHITE, COLOR_WHITE, false);
#endif

}