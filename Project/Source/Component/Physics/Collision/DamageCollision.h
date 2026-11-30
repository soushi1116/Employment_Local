#pragma once
#include "DxLib.h"
#include "../../../MyMath/MyMath.h"
#include "CollisionBase.h"
#include <vector>
#include <memory>

class CharacterParameter;

class DamageCollision : public CollisionBase
{
public:
	DamageCollision(GameObject* owner);
	~DamageCollision();

	void Draw() override;

	SphereCollData GetDamageCollData() const { return m_SphereCollData; }

	bool IsActive() const { return m_Active; }
	bool IsBoss() const { return m_IsBoss; }
	int GetDamage() const { return m_Damage; }
	int GetParentIndex() const { return m_ParentIndex; }
	bool AlreadyHit(int index)
	{
		for (int i : m_HitIndex)
		{
			if (i == index) return true;
		}
		return false;
	}

	void SetRadius(float radius) { m_SphereCollData.radius = radius; }
	void SetActive(bool active) 
	{
		// 非アクティブ→アクティブにするときにHitIndex初期化
		if (active && !m_Active) m_HitIndex.clear();
		m_Active = active;
	}

	void SetDamage(int damage) { m_Damage = damage; }
	void SetParentIndex(int index) { m_ParentIndex = index; }
	void AddHitIndex(int index) { m_HitIndex.push_back(index); }
	void ClearHitIndex() { m_HitIndex.clear(); }
	void SetIsBoss(bool isBoss) { m_IsBoss = isBoss; }

private:
	SphereCollData m_SphereCollData;
	bool m_Active;
	bool m_IsBoss;
	int m_Damage;
	int m_ParentIndex;
	std::vector<int> m_HitIndex;

	std::weak_ptr<CharacterParameter> m_ParentParameter;
};