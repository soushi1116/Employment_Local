#pragma once
#include <memory>

class Physics3D;
class CharacterInput;
class CharacterParameter;
class Animator;
class DamageCollision;

namespace CharacterContext
{
	struct SharedMembers
	{
		std::shared_ptr<Physics3D> physics3DShared;
		std::shared_ptr<CharacterInput> inputShared;
		std::shared_ptr<CharacterParameter> parameterShared;
		std::shared_ptr<Animator> animatorShared;
		bool isSafety = false;
	};

	struct WeakMembers
	{
		std::weak_ptr<Physics3D> physics3DWeak;
		std::weak_ptr<CharacterInput> inputWeak;
		std::weak_ptr<CharacterParameter> parameterWeak;
		std::weak_ptr<Animator> animatorWeak;
	};

	inline SharedMembers CheckMemberPtrs(WeakMembers weakPtrs)
	{
		SharedMembers ptrs;

		ptrs.animatorShared = weakPtrs.animatorWeak.lock();
		ptrs.inputShared = weakPtrs.inputWeak.lock();
		ptrs.parameterShared = weakPtrs.parameterWeak.lock();
		ptrs.physics3DShared = weakPtrs.physics3DWeak.lock();

		if (!ptrs.animatorShared || !ptrs.inputShared || !ptrs.parameterShared || !ptrs.physics3DShared)
		{
			ptrs.isSafety = false;
		}
		else
		{
			ptrs.isSafety = true;
		}

		return ptrs;
	}
}