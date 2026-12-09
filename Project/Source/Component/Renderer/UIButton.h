#pragma once
#include "RendererBase.h"
#include "DxLib.h"
#include "../../MyMath/MyMath.h"
#include <memory>

class GameObject;
class SpriteRenderer;
class UIButtonGroup;

class UIButton : public RendererBase, public std::enable_shared_from_this<UIButton>
{
public:
	UIButton(GameObject* owner, const char* filePath);
	~UIButton();

	void Start() override;
	void Update() override;

public:
	MyMath::VECTOR_INT GetIndex() const { return m_Index; }
	bool IsSelected() const { return m_IsSelected; }

	void SetIndex(MyMath::VECTOR_INT index) { m_Index = index; }
	void SetIsSelected(bool isSelected) { m_IsSelected = isSelected; }
	void SetSelectable(bool isSelectable) { m_IsSelectable = isSelectable; }

	void SetParent(std::weak_ptr<UIButtonGroup> parent);

private:
	MyMath::VECTOR_INT m_Index;
	bool m_IsSelected;
	bool m_IsSelectable;
	std::weak_ptr<SpriteRenderer> m_SpriteRenderer;
	std::weak_ptr<UIButtonGroup> m_ParentGroup;
};
