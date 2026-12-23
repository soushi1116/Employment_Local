#pragma once
#include "../Component.h"
#include "../../MyLibrary/MyMath/MyMath.h"

class GameObject;

enum ButtonType
{
	// HomeScene
	BUTTON_BATTLE,
	BUTTON_OPTION,

	BUTTON_TYPE_MAX,
	BUTTON_TYPE_NONE = -1
};

class Button : public Component
{
public:
	Button(GameObject* owner);
	~Button();

	void Start() override;
	void Update() override;

	void Execute();

	void SetIndex(int x, int y) { m_Index.x = x, m_Index.y = y; }
	MyMath::VECTOR_INT GetIndex() const { return m_Index; }

	void SetSelected(bool selected) { m_IsSelected = selected; }
	bool IsSelected() const { return m_IsSelected; }

	void SetType(ButtonType type) { m_Type = type; }
	ButtonType GetType() const { return m_Type; }

private:
	MyMath::VECTOR_INT m_Index;

	bool m_IsSelected;

	ButtonType m_Type;
};