#include "DebugCamera.h"
#include "../Component.h"
#include "../../GameObject/GameObject.h"
#include "../../MyLibrary/MyMath/MyMath.h"
#include "../../Input/Input.h"

constexpr float CAMERA_NEAR_CLIP = 1.0f;
constexpr float CAMERA_FAR_CLIP = 1000.0f;
constexpr float PLAYER_DISTANCE = -50.0f;
constexpr float CAMERA_ROTATION_SPEED = 0.01f;
constexpr float CAMERA_MOVE_SPEED = 0.3f;
constexpr float CAMERA_LOOK_DOWN = 0.5f;

constexpr float ROT_X_MAX = DX_PI_F / 3.0f;
constexpr float ROT_X_MIN = -DX_PI_F / 24.0f;
constexpr float ROT_Y_MAX = DX_PI_F;
constexpr float ROT_Y_MIN = -DX_PI_F;

DebugCamera::DebugCamera(GameObject* owner) : Component(owner)
{
	m_UpVec = MyMath::VecZero();
	m_TargetPos = MyMath::VecZero();
	m_TargetRot = MyMath::VecZero();
}

DebugCamera::~DebugCamera()
{

}

void DebugCamera::Start()
{
	SetCameraNearFar(CAMERA_NEAR_CLIP, CAMERA_FAR_CLIP);

	m_UpVec = VGet(0.0f, 1.0f, 0.0f);

	m_Owner->SetRot(MyMath::VecX(CAMERA_LOOK_DOWN));

	m_TargetPos.y = 10.0f;
	m_TargetRot.x = CAMERA_LOOK_DOWN;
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

	int stickX = Input::GetRightStickX(), stickY = Input::GetRightStickY();

	if (abs(stickX) > 500)
	{
		m_TargetRot.y += CAMERA_ROTATION_SPEED * static_cast<float>(stickX) / 1000.0f;
	}
	if (abs(stickY) > 500)
	{
		m_TargetRot.x += CAMERA_ROTATION_SPEED * static_cast<float>(stickY) / 1000.0f;
	}

	if (m_TargetRot.x > ROT_X_MAX) m_TargetRot.x = ROT_X_MAX;
	if (m_TargetRot.x < ROT_X_MIN) m_TargetRot.x = ROT_X_MIN;
	if (m_TargetRot.y > ROT_Y_MAX) m_TargetRot.y -= DX_TWO_PI_F;
	if (m_TargetRot.y < ROT_Y_MIN) m_TargetRot.y += DX_TWO_PI_F;
}

void DebugCamera::Update()
{
	VECTOR vecOrigin = MyMath::VecScale(m_TargetPos, -1.0f);
	MATRIX playerOrigin = MyMath::MatTranslation(vecOrigin);

	MATRIX distance = MyMath::MatTranslation(VGet(0.0f, 0.0f, PLAYER_DISTANCE));

	//VECTOR cameraRot = m_Owner->GetTransform().m_Rot;
	VECTOR cameraRot = m_TargetRot;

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