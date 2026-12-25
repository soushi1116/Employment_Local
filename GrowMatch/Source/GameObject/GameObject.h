#pragma once
#include "DxLib.h"
#include "../Component/Component.h"
#include "GameObjectParameter.h"
#include <vector>
#include <memory>
#include <utility>
#include <string>
#include <algorithm>

class GameObject
{
public:
	GameObject();
	virtual ~GameObject();

	void Start();
	void Step();
	void Update();
	void Draw();

	void ApplyMove();

	template <typename T, typename... Args>
	std::shared_ptr<T> AddComponent(Args&&... args)
	{
		auto component = std::make_shared<T>(this, std::forward<Args>(args)...);
		m_Components.push_back(component);
		return component;
	}

	template <typename T>
	std::shared_ptr<T> GetComponent()
	{
		for (auto& component : m_Components)
		{
			if (auto casted = std::dynamic_pointer_cast<T>(component))
			{
				return casted;
			}
		}
		return nullptr;
	}

	template <typename T>
	void RemoveComponent()
	{
		m_Components.erase(
			std::remove_if(m_Components.begin(), m_Components.end(),
				[](const auto& component) {
					return std::dynamic_pointer_cast<T>(component) != nullptr;
				}),
			m_Components.end()
		);
	}

	void AddTag(Tag tag) { m_Tags.push_back(tag); }

	bool IsActive() const { return m_Active; }
	void SetActive(bool active) { m_Active = active; }

	struct Transform
	{
		VECTOR m_Pos = VGet(0.0f, 0.0f, 0.0f);
		VECTOR m_Scale = VGet(1.0f, 1.0f, 1.0f);
		VECTOR m_Rot = VGet(0.0f, 0.0f, 0.0f);
	};

	Transform GetTransform() const { return m_Transform; }

	void SetPos(VECTOR pos) { m_Transform.m_Pos = pos; }
	void SetScale(VECTOR scale) { m_Transform.m_Scale = scale; }
	void SetRot(VECTOR rot) { m_Transform.m_Rot = rot; }

	void AddMove(VECTOR move) { m_Move = VAdd(m_Move, move); }

private:
	std::vector<std::shared_ptr<Component>> m_Components;
	std::vector<Tag> m_Tags;

	bool m_Active;

	Transform m_Transform;

	VECTOR m_Move;
};
