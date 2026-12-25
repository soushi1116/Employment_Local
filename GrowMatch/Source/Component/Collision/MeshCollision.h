#pragma once
#include "../Component.h"
#include "DxLib.h"
#include <string>

class GameObject;

class MeshCollision : public Component
{
public:
	MeshCollision(GameObject* owner);
	~MeshCollision();

	void Start() override;
	void Update() override;
	void Draw() override;

	void LoadCollisionHandle(const std::string& filePath);
	int GetCollisionHandle() const { return m_CollisionHandle; }

private:
	int m_CollisionHandle;
};

