#include "SpriteRenderer.h"
#include "../Component.h"
#include "../../GameObject/GameObject.h"

SpriteRenderer::SpriteRenderer(GameObject* owner) 
	: Component(owner)
	, m_Handle(0)
	, m_CenterX(0)
	, m_CenterY(0)
	, m_Alpha(255)
	, m_Bright(255)
{

}

SpriteRenderer::~SpriteRenderer()
{
	DeleteGraph(m_Handle);
}

void SpriteRenderer::Start()
{

}

void SpriteRenderer::Update()
{

}

void SpriteRenderer::Draw()
{
	Component::Draw();

	VECTOR pos = m_Owner->GetTransform().m_Pos;
	VECTOR scale = m_Owner->GetTransform().m_Scale;
	float angle = m_Owner->GetTransform().m_Rot.x;

	int width = 0 , height = 0;

	GetGraphSize(m_Handle, &width, &height);

	m_CenterX = width / 2;
	m_CenterY = height / 2;

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, m_Alpha);

	SetDrawBright(m_Bright, m_Bright, m_Bright);

	DrawRotaGraph3(
		static_cast<int>(pos.x), static_cast<int>(pos.y),
		m_CenterX, m_CenterY, 
		static_cast<double>(scale.x), static_cast<double>(scale.y),
		static_cast<double>(angle),
		m_Handle, TRUE);

	SetDrawBright(255, 255, 255);

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void SpriteRenderer::LoadHandle(const std::string& filePath)
{
	m_Handle = LoadGraph(filePath.c_str());
}