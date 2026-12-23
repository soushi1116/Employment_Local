#include "ButtonGroup.h"
#include "Button.h"
#include "../../GameObject/GameObject.h"
#include "../../Input/Input.h"

constexpr int CURSOR_MOVE_INTERVAL = 15; // カーソル移動のインターバル（フレーム）

ButtonGroup::ButtonGroup(GameObject* owner)
	: Component(owner)
	, m_Active(false)
	, m_InactiveInvisible(false)
	, m_TotalIndex(MyMath::Vec2DInt(0, 0))
	, m_CurrentIndex(MyMath::Vec2DInt(0, 0))
	, m_FrameInterval(0)
{

}

ButtonGroup::~ButtonGroup()
{

}

void ButtonGroup::Start()
{
	m_FrameInterval = CURSOR_MOVE_INTERVAL;
}

void ButtonGroup::SetUp()
{
	for (const auto& button : m_Buttons)
	{
		const auto& buttonShared = button.lock();

		if (!buttonShared) continue;

		/*if (buttonShared->GetIndex().x <= m_TotalIndex.x && buttonShared->GetIndex().y <= m_TotalIndex.y)
		{
			buttonShared->SetSelectable(true);
		}
		else
		{
			buttonShared->SetSelectable(false);
		}*/
	}
}

void ButtonGroup::Update()
{
	if (m_FrameInterval > 0)
	{
		m_FrameInterval--;
	}

	CheckCursor();

	for (const auto& button : m_Buttons)
	{
		const auto& buttonShared = button.lock();

		/*if (!m_Active)
		{
			buttonShared->SetSelected(false);
			continue;
		}*/

		if (buttonShared->GetIndex().x == m_CurrentIndex.x && buttonShared->GetIndex().y == m_CurrentIndex.y)
		{
			buttonShared->SetSelected(true);
			m_CurrentSelectedButton = buttonShared;
		}
		else
		{
			buttonShared->SetSelected(false);
		}
	}

	CheckInput();
}

void ButtonGroup::CheckCursor()
{
	//if (!m_Active) return;

	// Sound* sound = SoundManager::GetInstance()->GetSound();

	if (Input::IsTriggerDPad(Input::D_PAD_UP))
	{
		if (m_CurrentIndex.y > 0)
		{
			//sound->PlaySE(SE_CURSOR_MOVE);
			m_CurrentIndex.y--;
			m_FrameInterval = CURSOR_MOVE_INTERVAL;
		}
	}
	if (Input::IsTriggerDPad(Input::D_PAD_RIGHT))
	{
		if (m_CurrentIndex.x < m_TotalIndex.x)
		{
			//sound->PlaySE(SE_CURSOR_MOVE);
			m_CurrentIndex.x++;
			m_FrameInterval = CURSOR_MOVE_INTERVAL;
		}
	}
	if (Input::IsTriggerDPad(Input::D_PAD_DOWN))
	{
		if (m_CurrentIndex.y < m_TotalIndex.y)
		{
			//sound->PlaySE(SE_CURSOR_MOVE);
			m_CurrentIndex.y++;
			m_FrameInterval = CURSOR_MOVE_INTERVAL;
		}
	}
	if (Input::IsTriggerDPad(Input::D_PAD_LEFT))
	{
		if (m_CurrentIndex.x > 0)
		{
			//sound->PlaySE(SE_CURSOR_MOVE);
			m_CurrentIndex.x--;
			m_FrameInterval = CURSOR_MOVE_INTERVAL;
		}
	}

	/*if (m_FrameInterval <= 0)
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
	}*/
}

void ButtonGroup::CheckInput()
{
	if (Input::IsTriggerButton(Input::BUTTON_B))
	{
		std::shared_ptr<Button> currentSelected = m_CurrentSelectedButton.lock();

		if (currentSelected) currentSelected->Execute();
	}
}