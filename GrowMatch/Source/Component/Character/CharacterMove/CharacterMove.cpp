#include "CharacterMove.h"
#include "../../Component.h"
#include "../../../GameObject/GameObject.h"
#include "../../../Input/Input.h"
#include "../../../MyLibrary/MyMath/MyMath.h"
#include "../../Renderer/ModelRenderer.h"

constexpr float CHARACTER_MOVE_SPEED = 0.25f;
constexpr float CHARACTER_ROTATION_SPEED = 0.25f;

CharacterMove::CharacterMove(GameObject* owner) : Component(owner)
{
	m_Forward = MyMath::VecZero();
	m_Right = MyMath::VecZero();
}

CharacterMove::~CharacterMove()
{

}

void CharacterMove::Start()
{

}

void CharacterMove::Update()
{
	float rotY = m_Owner->GetTransform().m_Rot.y;

	m_Forward = VNorm(VGet(sinf(rotY), 0.0f, cosf(rotY)));
	m_Right = VNorm(VGet(cos(rotY), 0.0f, -sinf(rotY)));

	VECTOR newPos = m_Owner->GetTransform().m_Pos;

	if (Input::IsInputDPad(Input::D_PAD_UP))
	{
		newPos = VAdd(newPos, VScale(m_Forward, CHARACTER_MOVE_SPEED));
	}
	if (Input::IsInputDPad(Input::D_PAD_DOWN))
	{
		newPos = VAdd(newPos, VScale(m_Forward, -CHARACTER_MOVE_SPEED));
	}
	if (Input::IsInputDPad(Input::D_PAD_RIGHT))
	{
		newPos = VAdd(newPos, VScale(m_Right, CHARACTER_MOVE_SPEED));
	}
	if (Input::IsInputDPad(Input::D_PAD_LEFT))
	{
		newPos = VAdd(newPos, VScale(m_Right, -CHARACTER_MOVE_SPEED));
	}

	int rightStickX = Input::GetRightStickX();

	float newRotY = m_Owner->GetTransform().m_Rot.y;

	if (abs(rightStickX) > 100)
	{
		newRotY += static_cast<float>(rightStickX) * CHARACTER_ROTATION_SPEED / 10000.0f;
	}

	m_Owner->SetPos(newPos);
	m_Owner->GetComponent<ModelRenderer>()->SetModelPos(newPos);

	m_Owner->SetRot(MyMath::VecY(newRotY));
	m_Owner->GetComponent<ModelRenderer>()->SetModelRot(MyMath::VecY(newRotY));
}