#include "SphereCollision.h"
#include "../Component.h"
#include "../../GameObject/GameObject.h"
#include "../../MyLibrary/MyMath/MyMath.h"

SphereCollision::SphereCollision(GameObject* owner)
	: Component(owner)
	, m_Radius(0.0f)
	, m_RadiusOffset(1.0f)
{
	m_CenterPos = MyMath::VecZero();
}

SphereCollision::~SphereCollision()
{

}

void SphereCollision::Start()
{
	m_Radius = m_Owner->GetTransform().m_Scale.y / 2.0f * m_RadiusOffset;
	SetCenterPos(m_Owner->GetTransform().m_Pos);
}

void SphereCollision::Update()
{
	
}

void SphereCollision::Draw()
{
	Component::Draw();

	DrawSphere3D(m_CenterPos, m_Radius, 32, GetColor(255, 255, 255), GetColor(255, 255, 255), FALSE);
}

void SphereCollision::SetCenterPos(VECTOR pos)
{
	m_CenterPos = VAdd(pos, MyMath::VecY(m_Radius));
}