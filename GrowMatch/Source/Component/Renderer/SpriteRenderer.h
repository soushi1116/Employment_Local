#pragma once
#include "../Component.h"
#include <string>

class GameObject;

class SpriteRenderer : public Component
{
public:
	SpriteRenderer(GameObject*  owner);
	~SpriteRenderer();

public:
	void Start() override;
	void Update() override;
	void Draw() override;

	void LoadHandle(const std::string& filePath);

	void SetAlpha(int alpha) { m_Alpha = alpha; }
	void SetBright(int bright) { m_Bright = bright; }

private:
	int m_Handle;

	int m_CenterX;
	int m_CenterY;

	int m_Alpha;
	int m_Bright;
};