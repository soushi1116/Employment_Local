#include "CollisionFunction.h"
#include "../../MyLibrary/MyMath/MyMath.h"
#include "../../Component/Collision/MeshCollision.h"
#include "../../Component/Collision/SphereCollision.h"

namespace CollisionFunction
{
	VECTOR CollisionCharacterStage
	(std::shared_ptr<SphereCollision> character, std::shared_ptr<MeshCollision> stage)
	{
		VECTOR result = MyMath::VecZero();

		int stageHandle = stage->GetCollisionHandle();

		VECTOR characterPos = character->GetCenterPos();
		float characterRadius = character->GetRadius();

		MV1_COLL_RESULT_POLY_DIM hitResult = MV1CollCheck_Sphere(stageHandle, -1, characterPos, characterRadius);

		for (int i = 0; i < hitResult.HitNum; i++)
		{
			MV1_COLL_RESULT_POLY polygon = hitResult.Dim[i];

			VECTOR hitPosToCenter = MyMath::VecCreate(polygon.HitPosition, characterPos);
			float distance = VSize(hitPosToCenter);
			float pushBackScale = characterRadius - distance;

			if (polygon.Normal.y > 0.1f)
			{
				if (pushBackScale > VSize(result))
				{
					if (VSize(hitPosToCenter) > 0.0001f)
					{
						result = VScale(VNorm(hitPosToCenter), pushBackScale);
					}
					else
					{
						result = VScale(polygon.Normal, pushBackScale);
					}
				}
			}
		}

		MV1CollResultPolyDimTerminate(hitResult);

		return result;
	}
}