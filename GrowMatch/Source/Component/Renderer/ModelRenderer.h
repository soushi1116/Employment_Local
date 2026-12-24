#pragma once
#include "../Component.h"
#include <string>
#include "DxLib.h"

class GameObject;

class ModelRenderer : public Component
{
public:
	ModelRenderer(GameObject* owner);
	~ModelRenderer();

	void Start() override;
	void Update() override;
	void Draw() override;

	void LoadHandle(const std::string& filePath);
	void SetTexture(const std::string& filePath);

	void SetModelPos(VECTOR pos) const;
	void SetModelRot(VECTOR rot) const;
	void SetModelScale(VECTOR scale) const;


private:
	int m_Handle;
	int m_TextureHandle;
};

