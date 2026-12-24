#include "CharacterInput.h"
#include "../../Component.h"
#include "../../../GameObject/GameObject.h"
#include "../../../Input/Input.h"

CharacterInput::CharacterInput(GameObject* owner) : Component(owner)
{

}

CharacterInput::~CharacterInput()
{

}

void CharacterInput::Start()
{

}

void CharacterInput::Update()
{
	if (Input::IsInputDPad(Input::D_PAD_UP))
	{

	}
}
