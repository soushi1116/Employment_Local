#pragma once
#include "CharacterMove.h"

namespace StateManager
{
	void CreateState(CharacterContext::SharedMembers sharedPtrs, CharacterStateType type);
	void DeleteState(CharacterContext::SharedMembers sharedPtrs);
}