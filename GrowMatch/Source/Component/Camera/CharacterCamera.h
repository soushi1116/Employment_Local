#pragma once
#include "../Component.h"
#include "DxLib.h"
#include <memory>

class GameObject;

class CharacterCamera : public Component
{
public:
	CharacterCamera(GameObject* owner);
	~CharacterCamera();

	void Start() override;
	void Step() override;
	void Update() override;
	void Draw() override;

	void SetTargetObj(std::shared_ptr<GameObject> targetObj) { m_TargetObj = targetObj; }

private:
	VECTOR m_UpVec;
	VECTOR m_TargetPos;
	VECTOR m_TargetRot;

	std::weak_ptr<GameObject> m_TargetObj;
};

