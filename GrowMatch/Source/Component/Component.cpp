#include "Component.h"
#include "../GameObject/GameObject.h"

Component::Component(GameObject* owner) : m_Owner(owner)
{

}

Component::~Component()
{

}

void Component::Step()
{

}

void Component::Draw()
{

}