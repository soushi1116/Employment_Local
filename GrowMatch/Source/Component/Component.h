#pragma once
#include <string>
#include <memory>

class GameObject;
class SpriteRenderer;

class Component
{
public:
	Component(GameObject* owner);
	virtual ~Component();

	virtual void Start() = 0;
	virtual void Step();
	virtual void Update() = 0;
	virtual void Draw();

	GameObject* GetOwner() const { return m_Owner; }

protected:
	GameObject* m_Owner;
};