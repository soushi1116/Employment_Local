#include "ModelRenderer.h"
#include "../Component.h"
#include "../../GameObject/GameObject.h"

ModelRenderer::ModelRenderer(GameObject* owner) 
	: Component(owner)
	, m_Handle(-1)
	, m_TextureHandle(-1)
{

}

ModelRenderer::~ModelRenderer()
{

}

void ModelRenderer::Start()
{

}

void ModelRenderer::Update()
{

}

void ModelRenderer::Draw()
{
	Component::Draw();

	int currentTexture = MV1GetTextureGraphHandle(m_Handle, 0);

	// テクスチャありかつ未割り当てのときのみ割り当て
	if (currentTexture != m_TextureHandle && m_TextureHandle != -1)
	{
		MV1SetTextureGraphHandle(m_Handle, 0, m_TextureHandle, true);
	}

	MV1DrawModel(m_Handle);
}

void ModelRenderer::LoadHandle(const std::string& filePath)
{
	m_Handle = MV1LoadModel(filePath.c_str());
}

void ModelRenderer::SetTexture(const std::string& filePath)
{
	m_TextureHandle = LoadGraph(filePath.c_str());
}

void ModelRenderer::SetModelPos(VECTOR pos) const
{
	MV1SetPosition(m_Handle, pos);
}

void ModelRenderer::SetModelRot(VECTOR rot) const
{
	MV1SetRotationXYZ(m_Handle, rot);
}

void ModelRenderer::SetModelScale(VECTOR scale) const
{
	MV1SetScale(m_Handle, scale);
}