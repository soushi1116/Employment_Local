#include "UIButtonGroup.h"
#include "../GameObject.h"
#include "../../Sound/SoundManager.h"
#include "../Timer/Timer.h"

constexpr int CURSOR_MOVE_INTERVAL = 15; // カーソル移動のインターバル（フレーム）

UIButtonGroup::UIButtonGroup(GameObject* owner)
	: Component(owner)
	, m_Active(false)
	, m_InactiveInvisible(false)
	, m_GroupName(GROUP_NAME_NONE)
	, m_TotalIndex(MyMath::Vec2DInt(0, 0))
	, m_CurrentIndex(MyMath::Vec2DInt(0, 0))
	, m_FrameInterval(0)
{

}

UIButtonGroup::~UIButtonGroup()
{

}

void UIButtonGroup::Start()
{
	m_CurrentIndex = MyMath::Vec2DInt(1, 1);

	m_FrameInterval = CURSOR_MOVE_INTERVAL;
}

void UIButtonGroup::SetUp()
{
	for (const auto& button : m_UIButtons)
	{
		const auto& buttonShared = button.lock();

		if (!buttonShared) continue;

		if (buttonShared->GetIndex().x <= m_TotalIndex.x && buttonShared->GetIndex().y <= m_TotalIndex.y)
		{
			buttonShared->SetSelectable(true);
		}
		else
		{
			buttonShared->SetSelectable(false);
		}
	}
}

void UIButtonGroup::Update()
{
	if (m_FrameInterval > 0)
	{
		m_FrameInterval--;
	}

	for (const auto& button : m_UIButtons)
	{
		const auto& buttonShared = button.lock();

		if (!m_Active)
		{
			buttonShared->SetIsSelected(false);
			continue;
		}

		if (buttonShared->GetIndex().x == m_CurrentIndex.x && buttonShared->GetIndex().y == m_CurrentIndex.y)
		{
			buttonShared->SetIsSelected(true);
		}
		else
		{
			buttonShared->SetIsSelected(false);
		}

	}
}

void UIButtonGroup::CheckCursor(std::shared_ptr<UIInput> input)
{
	if (!m_Active) return;

	Sound* sound = SoundManager::GetInstance()->GetSound();

	if (m_FrameInterval <= 0)
	{
		if (input->IsInputUI(CURSOR_UP))
		{
			if (m_CurrentIndex.y > 1)
			{
				sound->PlaySE(SE_CURSOR_MOVE);
				m_CurrentIndex.y--;
				m_FrameInterval = CURSOR_MOVE_INTERVAL;
			}
		}
		if (input->IsInputUI(CURSOR_RIGHT))
		{
			if (m_CurrentIndex.x < m_TotalIndex.x)
			{
				sound->PlaySE(SE_CURSOR_MOVE);
				m_CurrentIndex.x++;
				m_FrameInterval = CURSOR_MOVE_INTERVAL;
			}
		}
		if (input->IsInputUI(CURSOR_DOWN))
		{
			if (m_CurrentIndex.y < m_TotalIndex.y)
			{
				sound->PlaySE(SE_CURSOR_MOVE);
				m_CurrentIndex.y++;
				m_FrameInterval = CURSOR_MOVE_INTERVAL;
			}
		}
		if (input->IsInputUI(CURSOR_LEFT))
		{
			if (m_CurrentIndex.x > 1)
			{
				sound->PlaySE(SE_CURSOR_MOVE);
				m_CurrentIndex.x--;
				m_FrameInterval = CURSOR_MOVE_INTERVAL;
			}
		}
	}
}
