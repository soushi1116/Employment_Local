#include "Gravity.h"
#include "../Component.h"
#include "../../GameObject/GameObject.h"
#include "../../MyLibrary/MyMath/MyMath.h"

Gravity::Gravity(GameObject* owner) 
	: Component(owner)
	, m_Gravity(0.0f)
	, m_CurrentGravity(0.0f)
	, m_Randing(false)
{

}

Gravity::~Gravity()
{

}

void Gravity::Start()
{

}

void Gravity::Update()
{
	m_CurrentGravity = m_Randing ? 0.0f : m_CurrentGravity + m_Gravity;

	m_Owner->AddMove(MyMath::VecY(m_CurrentGravity));
}

void Gravity::Draw()
{
	Component::Draw();

	DrawFormatString(0, 0, GetColor(255, 255, 255), "Gravity:%d", m_Randing);
}