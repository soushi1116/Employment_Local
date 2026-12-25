#include "GameObject.h"
#include "../MyLibrary/MyMath/MyMath.h"
#include "../Component/Renderer/ModelRenderer.h"
#include "../Component/Collision/SphereCollision.h"

GameObject::GameObject()
	:m_Active(false)
{
	m_Move = MyMath::VecZero();
}

GameObject::~GameObject()
{

}

void GameObject::Start()
{
	for (const auto& component : m_Components)
	{
		component->Start();
	}
}

void GameObject::Step()
{
	m_Move = MyMath::VecZero();

	for (const auto& component : m_Components)
	{
		component->Step();
	}
}

void GameObject::Update()
{
	for (const auto& component : m_Components)
	{
		component->Update();
	}
}

void GameObject::Draw()
{
	for (const auto& component : m_Components)
	{
		component->Draw();
	}
}

void GameObject::ApplyMove()
{
	m_Transform.m_Pos = VAdd(m_Transform.m_Pos, m_Move);

	std::shared_ptr<ModelRenderer> model = this->GetComponent<ModelRenderer>();

	if (model)
	{
		model->SetModelPos(m_Transform.m_Pos);
		model->SetModelRot(m_Transform.m_Rot);
	}

	std::shared_ptr<SphereCollision> sphereCollision = this->GetComponent<SphereCollision>();

	if (sphereCollision)
	{
		sphereCollision->SetCenterPos(m_Transform.m_Pos);
	}
}