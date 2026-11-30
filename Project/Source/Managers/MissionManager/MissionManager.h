#pragma once
#include "DxLib.h"
#include <vector>
#include <list>
#include <string>
#include <memory>
#include "../Singleton.h"
#include "../../MyMath/MyMath.h"

const VECTOR MISSION_DEFAULT_POS = MyMath::Vec2D(1300.0f, 200.0f);
const VECTOR MISSION_ICON_POS_OFFSET = MyMath::Vec2D(250.0f, 0.0f);
const VECTOR MISSION_TEXT_POS_OFFSET = MyMath::Vec2D(120.0f, -10.0f);

constexpr float MISSION_GRAPH_SIZE_OFFSET = 0.7f;
constexpr float MISSION_ICON_SIZE_OFFSET = 0.5f;

constexpr float MISSION_POS_Y_INTERVAL = 100.0f;

constexpr int MISSION_LIFE_TIME = 45;

constexpr int MISSION_NUM_MAX = 4;

class GameObject;
class Mission;

class MissionManager : public Singleton<MissionManager>
{
public:
	MissionManager();
	~MissionManager();

	void Update();

public:
	std::vector<std::shared_ptr<GameObject>> CreateMission();

private:
	static MissionManager* m_Instance;

	std::vector<std::vector<std::weak_ptr<GameObject>>> m_Missions;
};