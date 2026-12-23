#pragma once
#include "../Component.h"
#include <memory>
#include <vector>
#include "../../MyLibrary/MyMath/MyMath.h"

class GameObject;
class Button;

class ButtonGroup : public Component
{
public:
	ButtonGroup(GameObject* owner);
	~ButtonGroup();

	void Start() override;
	void Update() override;

	void SetUp();

public:
	void AddButton(std::weak_ptr<Button> button) { m_Buttons.push_back(button); }
	void SetActive(bool active) { m_Active = active; }

	void SetTotalIndex(int x, int y) { m_TotalIndex.x = x, m_TotalIndex.y = y; }
	MyMath::VECTOR_INT GetCurrentIndex() const { return m_CurrentIndex; }

	void CheckCursor();
	void CheckInput();

	bool IsActive() { return m_Active; }

	void SetInactiveInvisible(bool invisible) { m_InactiveInvisible = invisible; }
	bool IsInactiveInvisible() const { return m_InactiveInvisible; }

private:
	bool m_Active;
	bool m_InactiveInvisible; // 非アクティブ時に　true:描画しない　false:暗く描画

	MyMath::VECTOR_INT m_TotalIndex;
	MyMath::VECTOR_INT m_CurrentIndex;

	std::vector<std::weak_ptr<Button>> m_Buttons;
	std::weak_ptr<Button> m_CurrentSelectedButton;

	int m_FrameInterval;
};
