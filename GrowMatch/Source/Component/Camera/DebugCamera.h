#pragma once
#include "../Component.h"
#include "DxLib.h"
#include "CameraParam.h"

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
	CameraParam m_CameraParam;
};

