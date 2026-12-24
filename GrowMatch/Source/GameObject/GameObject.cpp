#include "GameObject.h"

GameObject::GameObject()
	:m_Active(false)
{

}

GameObject::~GameObject()
{

}

void GameObject::Start()
{
	for (const auto& component : m_Components)
	{
		component->Start();
	}
}

void GameObject::Step()
{
	for (const auto& component : m_Components)
	{
		component->Step();
	}
}

void GameObject::Update()
{
	for (const auto& component : m_Components)
	{
		component->Update();
	}
}

void GameObject::Draw()
{
	for (const auto& component : m_Components)
	{
		component->Draw();
	}
}