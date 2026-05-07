#include "Camera.h"
#include "Library/Input.h"
#include <DxLib.h>
#include <cmath>

namespace
{
	// 固定カメラ設定
	VECTOR FIXED_POS    = VGet(0.0f, 10.0f, -10.0f);
	VECTOR FIXED_TARGET = VGet(0.0f, 0.0f, 0.0f);

	// TPSカメラ設定
	float TPS_DISTANCE = 8.0f;
	float TPS_HEIGHT   = 4.0f;

	// OTSカメラ設定
	float OTS_DISTANCE     = 5.0f;
	float OTS_HEIGHT       = 2.5f;
	float OTS_RIGHT_OFFSET = 2.0f;

	CAMERA_MODE mode_ = CAMERA_FIXED;
}

void Camera::Init()
{
	SetCameraNearFar(0.1f, 1000.0f);
}

CAMERA_MODE Camera::GetMode()
{
	return mode_;
}

void Camera::Update(VECTOR playerPos, VECTOR playerDir)
{
	// Cキーでモード切替
	if (Input::IsKeyDown(KEY_INPUT_C))
	{
		mode_ = (CAMERA_MODE)((mode_ + 1) % 3);
	}

	if (mode_ == CAMERA_FIXED)
	{
		SetCameraPositionAndTarget_UpVecY(FIXED_POS, FIXED_TARGET);
	}
	else if (mode_ == CAMERA_TPS)
	{
		VECTOR back = VScale(playerDir, -TPS_DISTANCE);
		VECTOR camPos = VAdd(playerPos, back);
		camPos.y += TPS_HEIGHT;
		VECTOR target = VAdd(playerPos, VGet(0.0f, TPS_HEIGHT * 0.5f, 0.0f));
		SetCameraPositionAndTarget_UpVecY(camPos, target);
	}
	else
	{
		VECTOR up = VGet(0.0f, 1.0f, 0.0f);
		VECTOR right = VNorm(VCross(playerDir, up));

		VECTOR camPos = playerPos;
		camPos = VAdd(camPos, VScale(playerDir, -OTS_DISTANCE));
		camPos = VAdd(camPos, VScale(right, OTS_RIGHT_OFFSET));
		camPos.y += OTS_HEIGHT;

		VECTOR target = playerPos;
		target = VAdd(target, VScale(right, -OTS_RIGHT_OFFSET * 0.5f));
		target.y += OTS_HEIGHT * 0.5f;

		SetCameraPositionAndTarget_UpVecY(camPos, target);
	}
}
