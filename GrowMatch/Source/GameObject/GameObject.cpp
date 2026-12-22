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

}

void GameObject::Update()
{

}

void GameObject::Draw()
{
	for (const auto& component : m_Components)
	{
		component->Draw();
	}
}