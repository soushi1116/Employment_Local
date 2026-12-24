#pragma once
#include "../Component.h"
#include "DxLib.h"

class GameObject;

class DebugCamera : public Component
{
public:
	DebugCamera(GameObject* owner);
	~DebugCamera();

	void Start() override;
	void Step() override;
	void Update() override;
	void Draw() override;

private:
	VECTOR m_UpVec;
	VECTOR m_TargetPos;
	VECTOR m_TargetRot;
};

