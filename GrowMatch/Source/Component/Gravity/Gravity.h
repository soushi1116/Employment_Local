#pragma once
#include "../Component.h"

class GameObject;

class Gravity : public Component
{
public:
	Gravity(GameObject* owner);
	~Gravity();
	
	void Start() override;
	void Update() override;
	void Draw() override;

	void SetGravity(float gravity) { m_Gravity = gravity; }

	void SetRanding(bool randing) { m_Randing = randing; }

private:
	float m_Gravity;
	float m_CurrentGravity;

	bool m_Randing;
};

