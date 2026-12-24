#pragma once
#include "../../Component.h"

class GameObject;

class CharacterInput : public Component
{
public:
	CharacterInput(GameObject* owner);
	~CharacterInput();

	void Start() override;
	void Update() override;

private:

};

