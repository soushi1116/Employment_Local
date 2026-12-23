#pragma once
#include "../Component.h"
#include <string>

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

private:
	int m_Handle;
};

