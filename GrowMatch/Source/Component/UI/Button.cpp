#include "Button.h"
#include "../Component.h"
#include "../../GameObject/GameObject.h"
#include "../../Scene/SceneManager.h"
#include "../Renderer/SpriteRenderer.h"

Button::Button(GameObject* owner) 
	: Component(owner)
	, m_IsSelected(false)
	, m_Type(BUTTON_TYPE_NONE)
{
	m_Index = MyMath::VGetInt(0, 0, 0);
}

Button::~Button()
{

}

void Button::Start()
{

}

void Button::Update()
{
	int bright = m_IsSelected ? 255 : 128;
	float scale = m_IsSelected ? 1.1f : 1.0f;

	m_Owner->GetComponent<SpriteRenderer>()->SetBright(bright);
	m_Owner->SetScale(MyMath::VecSame(scale));

}

void Button::Execute()
{
	switch (m_Type)
	{
	case BUTTON_BATTLE:
		SceneManager::GetInstance()->ChangeScene(SCENE_BATTLE);
		break;
	case BUTTON_OPTION:
		SceneManager::GetInstance()->ChangeScene(SCENE_OPTION);
		break;
	case BUTTON_TYPE_MAX:
		break;
	case BUTTON_TYPE_NONE:
		break;
	default:
		break;
	}
}