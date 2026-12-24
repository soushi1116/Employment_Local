#include "DebugCamera.h"
#include "../Component.h"
#include "../../GameObject/GameObject.h"
#include "../../MyLibrary/MyMath/MyMath.h"
#include "../../Input/Input.h"

constexpr float CAMERA_NEAR_CLIP = 1.0f;
constexpr float CAMERA_FAR_CLIP = 1000.0f;
constexpr float PLAYER_DISTANCE = -50.0f;
constexpr float CAMERA_ROTATION_SPEED = 0.05f;
constexpr float CAMERA_MOVE_SPEED = 0.3f;
constexpr float CAMERA_LOOK_DOWN = 0.5f;

DebugCamera::DebugCamera(GameObject* owner) : Component(owner)
{
	m_UpVec = MyMath::VecZero();
	m_TargetPos = MyMath::VecZero();
}

DebugCamera::~DebugCamera()
{

}

void DebugCamera::Start()
{
	SetCameraNearFar(CAMERA_NEAR_CLIP, CAMERA_FAR_CLIP);

	m_UpVec = VGet(0.0f, 1.0f, 0.0f);

	m_Owner->SetRot(MyMath::VecX(CAMERA_LOOK_DOWN));
}

void DebugCamera::Step()
{
	Component::Step();

	if (Input::IsInputDPad(Input::D_PAD_RIGHT))
	{
		m_TargetPos.x += CAMERA_MOVE_SPEED;
	}
	if (Input::IsInputDPad(Input::D_PAD_LEFT))
	{
		m_TargetPos.x -= CAMERA_MOVE_SPEED;
	}
	if (Input::IsInputDPad(Input::D_PAD_UP))
	{
		m_TargetPos.z += CAMERA_MOVE_SPEED;
	}
	if (Input::IsInputDPad(Input::D_PAD_DOWN))
	{
		m_TargetPos.z -= CAMERA_MOVE_SPEED;
	}
}

void DebugCamera::Update()
{
	VECTOR vecOrigin = MyMath::VecScale(m_TargetPos, -1.0f);
	MATRIX playerOrigin = MyMath::MatTranslation(vecOrigin);

	float newDistance = PLAYER_DISTANCE;
	MATRIX distance = MyMath::MatTranslation(VGet(0.0f, 0.0f, newDistance));

	VECTOR cameraRot = m_Owner->GetTransform().m_Rot;

	MATRIX pitch = MyMath::MatRotationPitch(cameraRot.x);
	MATRIX yaw = MyMath::MatRotationYaw(cameraRot.y);

	MATRIX matPlayerPos = MyMath::MatTranslation(m_TargetPos);

	MATRIX cameraMat = MyMath::MatMult(matPlayerPos, yaw);
	cameraMat = MyMath::MatMult(cameraMat, pitch);
	cameraMat = MyMath::MatMult(cameraMat, distance);
	cameraMat = MyMath::MatMult(cameraMat, playerOrigin);

	VECTOR newPos = MyMath::MatTransform(cameraMat, m_TargetPos);

	SetCameraPositionAndTargetAndUpVec(newPos, m_TargetPos, m_UpVec);

	m_Owner->SetPos(newPos);
}

void DebugCamera::Draw()
{
	DrawSphere3D(m_TargetPos, 10.0f, 32, GetColor(255, 255, 255), GetColor(255, 255, 255), FALSE);

	DrawFormatString(0, 0, GetColor(255, 255, 255), "[%f, %f]", m_TargetPos.x, m_TargetPos.z);
}