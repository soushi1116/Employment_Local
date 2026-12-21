#include "MissionManager.h"
#include "DxLib.h"
#include "../../Component/AllComponents.h"
#include "../../Component/GameObject.h"
#include "../../Scene/SceneManager.h"
#include "../RendererManager/RendererManager.h"
#include "../CharacterManager/CharacterManager.h"
#include "../../MyColor/MyColor.h"
#include <algorithm>
#include "../../Sound/SoundManager.h"

constexpr int MISSION_DAMAGE_BORDAR = 100;
constexpr int MISSION_MOVE_BORDAR = 50;

MissionManager::MissionManager()
{

}

MissionManager::~MissionManager()
{

}

void MissionManager::Update()
{
	if (m_Missions.empty()) return;

	// 削除されるミッションの要素番号
	std::vector<int> removedIndex;

	// 非アクティブのミッションの要素番号取得
	for (int i = 0; i < static_cast<int>(m_Missions.size()); i++)
	{
		for (const auto& missionObj : m_Missions[i])
		{
			if (auto missionShared = missionObj.lock())
			{
				if (!missionShared->GetComponent<Mission>()) continue;

				if (!missionShared->IsActive())
				{
					removedIndex.push_back(i);
					break;
				}
			}
		}	
	}

	// 削除されたミッションがあれば位置を詰める
	if (!removedIndex.empty())
	{
		for (int i = 0; i < m_Missions.size(); i++)
		{
			int moveUp = 0;

			for (int index : removedIndex)
			{
				if (i > index) moveUp++;
			}

			if (moveUp == 0) continue;

			const auto& missionUI = m_Missions[i];

			for (int j = 0; j < missionUI.size(); j++)
			{
				const auto& uiObject = missionUI[j].lock();

				if (!uiObject->IsActive()) continue;

				const auto& spriteRenderer = uiObject->GetComponent<SpriteRenderer>();
				const auto& textRenderer = uiObject->GetComponent<TextRenderer>();

				VECTOR currentPos, newPos = MyMath::VecZero();

				float posYDelta = -MISSION_POS_Y_INTERVAL * moveUp;

				if (spriteRenderer)
				{
					currentPos = spriteRenderer->GetPos();
					newPos = VAdd(currentPos, MyMath::VecY(posYDelta));
					spriteRenderer->SetPos(newPos);
				}
				else if (textRenderer)
				{
					currentPos = textRenderer->GetPos();
					newPos = VAdd(currentPos, MyMath::VecY(posYDelta));
					textRenderer->SetPos(newPos);
				}
				else continue;
			}
		}

		for (int i = static_cast<int>(removedIndex.size() - 1); i >= 0; --i)
		{
			m_Missions.erase(m_Missions.begin() + removedIndex[i]);
		}
	}
}

/// <summary>
/// Mission生成
/// </summary>
/// <returns>生成したMissionオブジェクトの配列</returns>
std::vector<std::shared_ptr<GameObject>> MissionManager::CreateMission()
{
	std::vector<std::shared_ptr<GameObject>> missionObjs;

	// 最大数出ていたら生成しない
	if (m_Missions.size() >= MISSION_NUM_MAX) return missionObjs;
	
	MissionType missionType = static_cast<MissionType>(GetRand(MISSION_TYPE_MAX - 1));
	RewardType rewardType = static_cast<RewardType>(GetRand(REWARD_TYPE_MAX - 1));

	auto mission = std::make_shared<GameObject>();

	auto missionCmp = mission->AddComponent<Mission>();
	missionCmp->SetMissionType(missionType);
	missionCmp->SetRewardType(rewardType);

	auto missionTimer = mission->AddComponent<Timer>();
	missionTimer->CountStart(MISSION_LIFE_TIME);

	missionObjs.push_back(mission);

	// ミッションの画像ロード
	const char* graphPath = "";

	switch (missionType)
	{
	case DAMAGE:
		graphPath = "Data/UI/Mission/Damage.png";
		missionCmp->SetBordarNum(MISSION_DAMAGE_BORDAR);
		break;
	case MOVE:
		graphPath = "Data/UI/Mission/Move.png";
		missionCmp->SetBordarNum(MISSION_MOVE_BORDAR);
		break;
	case MISSION_TYPE_MAX:
		break;
	case MISSION_TYPE_NONE:
		break;
	default:
		break;
	}

	// 報酬のアイコン画像ロード
	const char* iconPath = "";

	switch (rewardType)
	{
	case HP_HEAL:
		iconPath = "Data/UI/BattleScene/HealIcon.png";
		break;
	case POWER_UP:
		iconPath = "Data/UI/BattleScene/PowerUpIcon.png";
		break;
	case DEFENCE_UP:
		iconPath = "Data/UI/BattleScene/DefenceUpIcon.png";
		break;
	case SPEED_UP:
		iconPath = "Data/UI/BattleScene/SpeedUpIcon.png";
		break;
	case REWARD_TYPE_MAX:
		break;
	case REWARD_TYPE_NONE:
		break;
	default:
		break;
	}

	RendererManager* rendererManager = RendererManager::GetInstance();

	// 既存のミッションの数だけ位置補正
	float posYOffset = MISSION_POS_Y_INTERVAL * m_Missions.size();

	// ミッションの画像生成
	VECTOR graphPos = VAdd(MISSION_DEFAULT_POS, MyMath::VecY(posYOffset));

	std::shared_ptr<GameObject> missionImage = rendererManager->CreateUIImage(graphPath, graphPos, VGet(MISSION_GRAPH_SIZE_OFFSET, MISSION_GRAPH_SIZE_OFFSET, 1.0f), 0.0f);

	missionImage->AddTag(TAG_MISSION);

	missionObjs.push_back(missionImage);

	missionCmp->SetGraphObj(missionImage);

	// 報酬のアイコン画像生成
	VECTOR iconPos = VAdd(graphPos, MISSION_ICON_POS_OFFSET);

	std::shared_ptr<GameObject> iconImage = rendererManager->CreateUIImage(iconPath, iconPos, VGet(MISSION_ICON_SIZE_OFFSET, MISSION_ICON_SIZE_OFFSET, 1.0f), 0.0f);

	missionImage->AddTag(TAG_MISSION);

	missionObjs.push_back(iconImage);

	missionCmp->SetIconObj(iconImage);

	// 達成状況のテキスト生成
	VECTOR textPos = VAdd(graphPos, MISSION_TEXT_POS_OFFSET);

	std::shared_ptr<GameObject> numTextObj = rendererManager->CreateUIText(textPos, COLOR_BLACK, MISSION_TEXT, "0 / 0");

	missionImage->AddTag(TAG_MISSION);

	missionObjs.push_back(numTextObj);

	missionCmp->SetTextObj(numTextObj);


	SceneBase* nowScene = SceneManager::GetInstance()->GetNowScene();
	for (auto& ui : missionObjs)
	{
		nowScene->Instantiate(ui);
	}

	m_Missions.emplace_back();

	auto& missionWeakVector = m_Missions.back();

	for (const auto& uiShared : missionObjs)
	{
		missionWeakVector.push_back(uiShared);
	}

	SoundManager::GetInstance()->GetSound()->PlaySE(SE_GET_MISSION);

	return missionObjs;
}