#pragma once
#include <DxLib.h>

enum CAMERA_MODE
{
	CAMERA_FIXED,
	CAMERA_TPS,
	CAMERA_OTS,
};

namespace Camera
{
	void Init();
	void Update(VECTOR playerPos, VECTOR playerDir);
	CAMERA_MODE GetMode();
}
