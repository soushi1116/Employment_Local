#include "CharacterParameter.h"
#include "../Physics/Collision/DamageCollision.h"
#include "../CharacterInput/CharacterInput.h"
#include "CharacterMove.h"
#include "../GameObject.h"
#include "../../MyMath/MyMath.h"
#include "../../MyColor/MyColor.h"
#include "../../Scene/SceneManager.h"
#include "../../Managers/BattleManager/BattleManager.h"
#include "../../Managers/CharacterManager/CharacterManager.h"
#include "../../Managers/MissionManager/MissionManager.h"
#include "../../FPS/FPSManager.h"
#include "../../Sound/SoundManager.h"
#include "../../Input/Input.h"
#include "CharacterCollision.h"
#include "StateManager.h"

constexpr float GRAVITY_ACCEL = 0.01f;
constexpr float CHARACTER_ROTATION_SPEED = 0.03f;

constexpr float STICK_INPUT_OFFSET = 10000.0f;

CharacterMove::CharacterMove(GameObject* owner) : Component(owner)
{
	
}

CharacterMove::~CharacterMove()
{
	
}

void CharacterMove::Start()
{
	m_WeakMembers.inputWeak = m_Owner->GetComponent<CharacterInput>();
	m_WeakMembers.physics3DWeak = m_Owner->GetComponent<Physics3D>();
	m_WeakMembers.parameterWeak = m_Owner->GetComponent<CharacterParameter>();
	m_WeakMembers.animatorWeak = m_Owner->GetComponent<Animator>();
}

void CharacterMove::Step()
{
	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	if (sharedPtrs.parameterShared->GetAction() != ACTION_DIE)
	{
		sharedPtrs.parameterShared->AddSkillPoint(1);
	}

	VECTOR move = MyMath::VecZero();

	auto nowScene = SceneManager::GetInstance()->GetNowScene();
	auto camera = nowScene->GetOneGameObjectByTag(TAG_CAMERA)->GetComponent<Camera>();

	float stickX = (float)sharedPtrs.inputShared->GetInputBattle(INPUT_MOVE_X) / STICK_INPUT_OFFSET;
	float stickY = (float)sharedPtrs.inputShared->GetInputBattle(INPUT_MOVE_Y) / STICK_INPUT_OFFSET;

	float rotY = 0.0f;

	if (sharedPtrs.parameterShared->IsPlayer())
	{
		rotY = camera->GetRot().y;
	}
	else
	{
		rotY = sharedPtrs.physics3DShared->GetRot().y;
	}

	VECTOR front = VGet(sinf(rotY), 0.0f, cosf(rotY));
	VECTOR right = VGet(cosf(rotY), 0.0f, -sinf(rotY));

	float rotYDelta = (float)sharedPtrs.inputShared->GetInputBattle(INPUT_ANGLE_ROT_X) / 1000.0f * CHARACTER_ROTATION_SPEED;

	if (sharedPtrs.animatorShared->IsFinish())
	{
		sharedPtrs.parameterShared->SetAction(CharacterAction::ACTION_NONE);
	}

	if (sharedPtrs.parameterShared->GetAction() == CharacterAction::ACTION_NONE)
	{
		VECTOR forwardMove = VScale(front, -stickY);
		VECTOR rightMove = VScale(right, stickX);

		move = VAdd(forwardMove, rightMove);

		if (VSize(move) < 0.05f && VSize(move) > 0.0f)
		{
			sharedPtrs.parameterShared->SetAnim(CharacterAnimationType::ANIMATION_WALK);
		}
		else if (VSize(move) >= 0.05f)
		{
			sharedPtrs.parameterShared->SetAnim(CharacterAnimationType::ANIMATION_RUN);
		}
		else
		{
			sharedPtrs.parameterShared->SetAnim(CharacterAnimationType::ANIMATION_STOP);
		}

		move = VScale(move, sharedPtrs.parameterShared->GetCurrentSpeed());
	}

	if (sharedPtrs.parameterShared->ActionAble())
	{
		if (sharedPtrs.inputShared->IsTriggerBattle(TRIGGER_ATTACK))
		{
			Attack();
			sharedPtrs.parameterShared->SetAnim(CharacterAnimationType::ANIMATION_ATTACK);
		}

		if (sharedPtrs.inputShared->IsTriggerBattle(TRIGGER_SKILL))
		{
			if (sharedPtrs.parameterShared->GetSkillPoint() >= SKILL_AND_SUPER_ATTACK_POINT_SPEND)
			{
				Skill();
				sharedPtrs.parameterShared->SetAnim(CharacterAnimationType::ANIMATION_SKILL);
			}
		}

		if (sharedPtrs.inputShared->IsTriggerBattle(TRIGGER_SUPER_ATTACK))
		{
			if (sharedPtrs.parameterShared->GetSuperAttackPoint() >= SKILL_AND_SUPER_ATTACK_POINT_SPEND)
			{
				SuperAttack();
				sharedPtrs.parameterShared->SetAnim(CharacterAnimationType::ANIMATION_SUPER_ATTACK);
			}
		}
	}

	if (sharedPtrs.parameterShared->GetHp() <= 0)
	{
		Die();
	}

	sharedPtrs.physics3DShared->AddMove(move);
	sharedPtrs.physics3DShared->AddRot(rotYDelta);

#ifdef _DEBUG
	// デバッグ用、スキル・必殺技ポイントを満タンに
	if (Input::IsTriggerKey(Input::KEY_Q))
	{
		sharedPtrs.parameterShared->AddSkillPoint(SKILL_AND_SUPER_ATTACK_POINT_MAX);
		sharedPtrs.parameterShared->AddSuperAttackPoint(SKILL_AND_SUPER_ATTACK_POINT_MAX);
	}
#endif // _DEBUG	
}

void CharacterMove::Update()
{
	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	if (sharedPtrs.parameterShared->IsChangeAnim())
	{
		sharedPtrs.animatorShared->PlayAnim(sharedPtrs.parameterShared->GetAnimType());

		sharedPtrs.parameterShared->RenewAnim();
	}

	sharedPtrs.animatorShared->UpdateAnim();

	auto states = sharedPtrs.parameterShared->GetStates();

	if (!states.empty())
	{
		bool isOverInterval = false;

		std::shared_ptr<Timer> timer;

		int stateIndex = 0;

		for (auto& state : states)
		{
			auto stateObj = state.lock();

			if (!stateObj) continue;

			auto stateCmp = stateObj->GetComponent<CharacterState>();

			if (stateCmp->GetType() == STATE_INVISIBLE)
			{
				auto modelCmp = m_Owner->GetComponent<ModelRenderer>();

				if (modelCmp != nullptr)
				{
					modelCmp->SetOpacity(0.5f);
				}
				continue;
			}

			VECTOR offset = MyMath::Vec2D(STATE_ICON_POS_INTERVAL.x * stateIndex, STATE_ICON_POS_INTERVAL.y * sharedPtrs.parameterShared->GetIndex());

			stateCmp->SetIconPos(VAdd(STATE_ICON_DEFAULT_POS, offset));

			stateIndex++;
		}
	}

	DeleteState();
}

void CharacterMove::Draw()
{
	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

#ifdef _DEBUG
	int power = sharedPtrs.parameterShared->GetCurrentPower();
	float defence = sharedPtrs.parameterShared->GetDefenceMagni();
	int killedNum = sharedPtrs.parameterShared->GetKilledNum();

	if (sharedPtrs.parameterShared->IsBoss())
	{
		//DrawFormatString(0, 0, COLOR_YELLOW, "SuperAttackPoint:%d", sharedPtrs.parameterShared->GetSuperAttackPoint());
	}
#endif // _DEBUG	
}

void CharacterMove::Attack()
{
	AttackDirOffset();

	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	sharedPtrs.parameterShared->SetAction(CharacterAction::ACTION_ATTACK);

	sharedPtrs.parameterShared->SetActionSEPlayed(false);
}

void CharacterMove::Skill()
{
	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	sharedPtrs.parameterShared->SetAction(CharacterAction::ACTION_SKILL);
	sharedPtrs.parameterShared->AddSkillPoint(-SKILL_AND_SUPER_ATTACK_POINT_SPEND);

	sharedPtrs.parameterShared->SetActionSEPlayed(false);
}

void CharacterMove::SuperAttack()
{
	AttackDirOffset();

	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	sharedPtrs.parameterShared->SetAction(CharacterAction::ACTION_SUPER_ATTACK);
	sharedPtrs.parameterShared->AddSuperAttackPoint(-SKILL_AND_SUPER_ATTACK_POINT_SPEND);

	sharedPtrs.parameterShared->SetActionSEPlayed(false);
}

void CharacterMove::CollisionStage(int stageCollisionHandle)
{
	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	CharacterCollision::CollisionStage(sharedPtrs, stageCollisionHandle);
}

void CharacterMove::CollisionCharacter(VECTOR pushBack)
{
	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	sharedPtrs.physics3DShared->AddPushBack(pushBack);
}

void CharacterMove::CollisionDamage(std::shared_ptr<DamageCollision> damageCollision)
{
	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	Damage(damageCollision->GetDamage());
	damageCollision->AddHitIndex(sharedPtrs.parameterShared->GetIndex());
}

void CharacterMove::CollisionItem(std::shared_ptr<GameObject> itemObj)
{
	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	CharacterCollision::CollisionItem(sharedPtrs, itemObj);
}

void CharacterMove::CollisionGimmick(std::shared_ptr<GameObject> gimmickObj)
{
	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	CharacterCollision::CollisionGimmick(sharedPtrs, gimmickObj);
}

void CharacterMove::Damage(int damage)
{
	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	sharedPtrs.parameterShared->DecreaseHP(damage);

	if (sharedPtrs.parameterShared->IsBoss())
	{
		BattleManager::GetInstance()->AddDamageAmount(damage);
	}

	EffectManager::GetInstance()->PlayEffect(EFFEKSEER_DAMAGE, sharedPtrs.physics3DShared);

	auto damageText = RendererManager::GetInstance()->CreateDamageText(sharedPtrs.parameterShared->IsBoss(), damage);

	SceneManager::GetInstance()->GetNowScene()->Instantiate(damageText);
}

void CharacterMove::HPHeal(int amount)
{
	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	sharedPtrs.parameterShared->IncreaseHP(amount);

	EffectManager::GetInstance()->PlayEffect(EFFEKSEER_HP_HEAL, sharedPtrs.physics3DShared);
}

void CharacterMove::Die()
{
	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	if (sharedPtrs.parameterShared->GetAction() == CharacterAction::ACTION_DIE) return;

	sharedPtrs.parameterShared->SetAnim(CharacterAnimationType::ANIMATION_DIE);
	sharedPtrs.parameterShared->SetAction(CharacterAction::ACTION_DIE);

	if (sharedPtrs.parameterShared->IsBoss())
	{
		BattleManager::GetInstance()->ChallengerWin();
	}
	else
	{
		BattleManager::GetInstance()->BossWin();
	}
}

void CharacterMove::CreateState(CharacterStateType type)
{
	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	StateManager::CreateState(sharedPtrs, type);
}

void CharacterMove::DeleteState()
{
	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	StateManager::DeleteState(sharedPtrs);
}

/// <summary>
/// 攻撃時にキャラクターの向きをカメラの向きに合わせる
/// </summary>
void CharacterMove::AttackDirOffset()
{
	CharacterContext::SharedMembers sharedPtrs = CharacterContext::CheckMemberPtrs(m_WeakMembers);

	if (!sharedPtrs.isSafety) return;

	if (sharedPtrs.parameterShared->IsPlayer())
	{
		auto nowScene = SceneManager::GetInstance()->GetNowScene();

		auto cameraObj = nowScene->GetOneGameObjectByTag(TAG_CAMERA);

		if (cameraObj == nullptr) return;

		auto cameraPhysics = cameraObj->GetComponent<Camera>();

		sharedPtrs.physics3DShared->SetDirAngleY(cameraPhysics->GetRot().y);
		sharedPtrs.physics3DShared->SetRot(VGet(0.0f, cameraPhysics->GetRot().y, 0.0f));
	}
}