#include "SceneBase.h"
#include <algorithm>
#include "SceneManager.h"
#include "../GameObject/GameObject.h"

SceneBase* SceneBase::s_Instance = nullptr;

SceneBase::SceneBase()
{
	s_Instance = this;
}

SceneBase::~SceneBase()
{

}

void SceneBase::Start()
{
	
}

void SceneBase::Update()
{
	for (const auto& gameObject : m_GameObjects)
	{
		gameObject->Step();
	}

	for (const auto& gameObject : m_GameObjects)
	{
		gameObject->Update();
	}
}

void SceneBase::LateUpdate()
{
	for (const auto& gameObject : m_GameObjects)
	{
		gameObject->ApplyMove();
	}
}

void SceneBase::Draw()
{
	for (const auto& gameObject : m_GameObjects)
	{
		gameObject->Draw();
	}
}

void SceneBase::Fin()
{
	m_GameObjects.clear();
}