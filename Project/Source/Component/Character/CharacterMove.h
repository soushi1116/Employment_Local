#pragma once
#include "DxLib.h"
#include "../Component.h"
#include "CharacterState.h"
#include <memory>
#include "../../Managers/EffectManager/EffectManager.h"
#include "../../MyMath/MyMath.h"
#include "CharacterContext.h"

class Physics3D;
class CharacterInput;
class CharacterParameter;
class Animator;
class DamageCollision;

constexpr int STATE_LIFE_TIME = 30;

const VECTOR STATE_ICON_DEFAULT_POS = MyMath::Vec2D(400.0f, 100.0f);
const VECTOR STATE_ICON_POS_INTERVAL = MyMath::Vec2D(50.0f, 150.0f);
constexpr float STATE_ICON_EXRATE = 0.7f;

class CharacterMove : public Component
{
public:
	CharacterMove(GameObject* owner);
	~CharacterMove();

	void Start() override;
	void Step() override;
	void Update() override;
	void Draw() override;

	void CollisionStage(int stageCollisionHandle);
	void CollisionCharacter(VECTOR pushBack);
	void CollisionDamage(std::shared_ptr<DamageCollision> damageCollision);
	void CollisionItem(std::shared_ptr<GameObject> itemObj);
	void CollisionGimmick(std::shared_ptr<GameObject> gimmickObj);

	virtual void Attack();
	virtual void Skill();
	virtual void SuperAttack();

	void Damage(int damage);
	void Die();
	void HPHeal(int amount);

	void CreateState(CharacterStateType type);
	void DeleteState();

	void AttackDirOffset();	

protected:
	CharacterContext::WeakMembers m_WeakMembers;
};