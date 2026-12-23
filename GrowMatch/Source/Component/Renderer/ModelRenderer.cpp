#include "ModelRenderer.h"
#include "../Component.h"
#include "../../GameObject/GameObject.h"

ModelRenderer::ModelRenderer(GameObject* owner) 
	: Component(owner)
	, m_Handle(0)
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

	MV1DrawModel(m_Handle);
}

void ModelRenderer::LoadHandle(const std::string& filePath)
{
	m_Handle = MV1LoadModel(filePath.c_str());
}