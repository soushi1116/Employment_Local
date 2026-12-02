#pragma once
#include "CharacterMove.h"
#include "../AllComponents.h"
#include "../GameObject.h"
#include "../../Scene/SceneManager.h"

namespace StateManager
{
	void CreateState(CharacterContext::SharedMembers sharedPtrs, CharacterStateType type)
	{
		auto stateObj = std::make_shared<GameObject>();

		std::shared_ptr<CharacterState> newState = stateObj->AddComponent<CharacterState>();

		newState->SetType(type);
		newState->SetActive(true);
		newState->SetParent(sharedPtrs.parameterShared);

		std::shared_ptr<Timer> newTimer = stateObj->AddComponent<Timer>();
		newState->SetTimer(newTimer);
		newTimer->CountStart(STATE_LIFE_TIME);
		newTimer->SetInterval(3);

		sharedPtrs.parameterShared->AddState(stateObj);

		const char* iconPath = "";

		switch (type)
		{
		case STATE_POWER_UP:
			EffectManager::GetInstance()->PlayEffect(EFFEKSEER_POWER_UP, sharedPtrs.physics3DShared);
			iconPath = "Data/UI/BattleScene/PowerUpIcon.png";
			sharedPtrs.parameterShared->AddPowerMagni(1.5f);
			break;
		case STATE_DEFENCE_UP:
			EffectManager::GetInstance()->PlayEffect(EFFEKSEER_DEFENCE_UP, sharedPtrs.physics3DShared);
			iconPath = "Data/UI/BattleScene/DefenceUpIcon.png";
			sharedPtrs.parameterShared->AddDefenceMagni(1.5f);
			break;
		case STATE_BOOST:
			EffectManager::GetInstance()->PlayEffect(EFFEKSEER_BOOST, sharedPtrs.physics3DShared);
			iconPath = "Data/UI/BattleScene/BoostIcon.png";
			sharedPtrs.parameterShared->AddPowerMagni(2.0f);
			sharedPtrs.parameterShared->AddDefenceMagni(0.5f);
			break;
		case STATE_SPEED_UP:
			EffectManager::GetInstance()->PlayEffect(EFFEKSEER_SPEED_UP, sharedPtrs.physics3DShared);
			iconPath = "Data/UI/BattleScene/SpeedUpIcon.png";
			sharedPtrs.parameterShared->AddSpeedMagni(1.5f);
			break;
		case STATE_POISONED:
			EffectManager::GetInstance()->PlayEffect(EFFEKSEER_POISON, sharedPtrs.physics3DShared);
			iconPath = "Data/UI/BattleScene/poisonIcon.png";
			break;
		case STATE_INVISIBLE:
			break;
		case STATE_TYPE_MAX:
			break;
		case STATE_TYPE_NONE:
			break;
		default:
			break;
		}

		auto iconRenderer = stateObj->AddComponent<SpriteRenderer>(iconPath);
		iconRenderer->SetActive(true);
		iconRenderer->SetExRate(VGet(STATE_ICON_EXRATE, STATE_ICON_EXRATE, 0.0f));

		newState->SetIcon(iconRenderer);

		SceneBase* nowScene = SceneManager::GetInstance()->GetNowScene();
		nowScene->Instantiate(stateObj);
	}

	void DeleteState(CharacterContext::SharedMembers sharedPtrs)
	{
		auto& states = sharedPtrs.parameterShared->GetStates();

		if (states.empty()) return;

		SceneBase* nowScene = SceneManager::GetInstance()->GetNowScene();

		states.erase(
			std::remove_if(states.begin(), states.end(),
				[](const auto& state)
				{
					auto statePtr = state.lock();

					if (!statePtr) return true;

					std::shared_ptr <CharacterState> stateCmp = statePtr->GetComponent<CharacterState>();

					if (!stateCmp) return true;

					if (!stateCmp->IsActive())
					{
						statePtr->SetActive(false);
						return true;
					}

					return false;
				}),
			states.end()
		);
	}
}