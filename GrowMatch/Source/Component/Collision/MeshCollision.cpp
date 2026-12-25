#include "MeshCollision.h"
#include "../Component.h"
#include "../../GameObject/GameObject.h"
#include "../../MyLibrary/MyMath/MyMath.h"

MeshCollision::MeshCollision(GameObject* owner)
	: Component(owner)
	, m_CollisionHandle(0)
{
	
}

MeshCollision::~MeshCollision()
{

}

void MeshCollision::Start()
{
	
}

void MeshCollision::Update()
{

}

void MeshCollision::Draw()
{
	Component::Draw();

	//MV1DrawModel(m_CollisionHandle);
}

void MeshCollision::LoadCollisionHandle(const std::string& filePath)
{
	m_CollisionHandle = MV1LoadModel(filePath.c_str());
}