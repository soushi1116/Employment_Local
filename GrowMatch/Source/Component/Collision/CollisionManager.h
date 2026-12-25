#pragma once
#include "../../Singleton/Singleton.h"
#include <memory>
#include <vector>

class MeshCollision;
class SphereCollision;

class CollisionManager : public Singleton<CollisionManager>
{
public:
	CollisionManager();
	~CollisionManager();

	void Update();

	void AddStageCollision(std::shared_ptr<MeshCollision> stageCollision) 
	{
		m_StageCollisions.push_back(stageCollision); 
	}

	void AddCharacterCollision(std::shared_ptr<SphereCollision> characterCollision)
	{
		m_CharacterCollisions.push_back(characterCollision);
	}

private:
	std::vector<std::weak_ptr<MeshCollision>> m_StageCollisions;
	std::vector<std::weak_ptr<SphereCollision>> m_CharacterCollisions;
};

