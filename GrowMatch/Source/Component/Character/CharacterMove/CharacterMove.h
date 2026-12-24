#pragma once
#include "../../Component.h"
#include "DxLib.h"

class GameObject;

class CharacterMove : public Component
{
public:
	CharacterMove(GameObject* owner);
	~CharacterMove();

	void Start() override;
	void Update() override;

private:
	VECTOR m_Forward;
	VECTOR m_Right;
};