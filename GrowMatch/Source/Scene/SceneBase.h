#pragma once
#include <vector>
#include <memory>
#include <algorithm>
#include "SceneParameter.h"

class GameObject;

class SceneBase
{
public:
	SceneBase();
	~SceneBase();

public:
	virtual void Init() = 0;
	virtual void Load() = 0;
	virtual void Start();
	virtual void Step() = 0;
	virtual void Update();
	virtual void LateUpdate();
	virtual void Draw();
	virtual void Fin();

	static SceneBase* GetInstance() { return s_Instance; }

protected:
	static SceneBase* s_Instance;

	std::vector<std::shared_ptr<GameObject>> m_GameObjects;
};