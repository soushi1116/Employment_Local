#pragma once
#include "../Component.h"
#include "DxLib.h"

class GameObject;

class SphereCollision : public Component
{
public:
	SphereCollision(GameObject* owner);
	~SphereCollision();

	void Start() override;
	void Update() override;
	void Draw() override;

	void SetRadiusOffset(float offset) { m_RadiusOffset = offset; }
	void SetCenterPos(VECTOR pos);

	VECTOR GetCenterPos() const { return m_CenterPos; }
	float GetRadius() const { return m_Radius; }

private:
	VECTOR m_CenterPos;
	float m_Radius;
	float m_RadiusOffset;
};

