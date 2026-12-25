#pragma once
#include "DxLib.h"
#include <memory>

class MeshCollision;
class SphereCollision;

namespace CollisionFunction
{
	VECTOR CollisionCharacterStage(std::shared_ptr<SphereCollision> character, std::shared_ptr<MeshCollision> stage);
}