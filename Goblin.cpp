#include "Goblin.h"
#include "Library/Time.h"
#include <DxLib.h>
#include <DirectXMath.h>
#include <cassert>
#include <cmath>

namespace
{
	const float MODEL_SCALE = 0.02f;          // モデルの表示スケール
	const float MOVE_SPEED = 2.0f;            // 移動速度
	const float ROT_SPEED = 180.0f;           // 回転速度（度/秒）
	const float WAIT_TIME_MIN = 0.5f;         // 待機時間の最小値
	const float WAIT_TIME_MAX = 1.5f;         // 待機時間の最大値
	const float MOVE_TIME_MIN = 1.5f;         // 同じ目標へ向かう最小時間
	const float MOVE_TIME_MAX = 3.0f;         // 同じ目標へ向かう最大時間
	const float ARRIVE_DISTANCE = 0.3f;       // 目標に到着したと判定する距離
	const float DEFAULT_TERRITORY_RADIUS = 4.0f;
	const float ROOT_ROT_Y = DX_PI_F;         // root用の向き補正

	const VECTOR INIT_POS = VGet(4.0f, 0.0f, 0.0f);
	const VECTOR INIT_DIR = VGet(0.0f, 0.0f, 1.0f);

	const char* GOBLIN_MODEL_PATH = "Assets/Character/Goblin/Goblin.mv1";
	const char* IDLE_ANIM_PATH = "Assets/Character/Goblin/Anim_Neutral.mv1";
	const char* WALK_ANIM_PATH = "Assets/Character/Goblin/Anim_Walk.mv1";
}

Goblin::Goblin()
	: GameObject(),
	hGoblin_(-1),
	hIdleAnim_(-1),
	hWalkAnim_(-1),
	currentAnimIndex_(-1),
	pos_(INIT_POS),
	dir_(INIT_DIR),
	territoryCenter_(INIT_POS),
	targetPos_(INIT_POS),
	territoryRadius_(DEFAULT_TERRITORY_RADIUS),
	speed_(MOVE_SPEED),
	rotY_(0.0f),
	rotYSpeed_(ROT_SPEED),
	currentAnimTime_(0.0f),
	waitTimer_(WAIT_TIME_MIN),
	moveTimer_(0.0f),
	state_(GOBLIN_IDLE)
{
	hGoblin_ = MV1LoadModel(GOBLIN_MODEL_PATH);
	assert(hGoblin_ > 0);
	hIdleAnim_ = MV1LoadModel(IDLE_ANIM_PATH);
	assert(hIdleAnim_ > 0);
	hWalkAnim_ = MV1LoadModel(WALK_ANIM_PATH);
	assert(hWalkAnim_ > 0);

	int root = MV1SearchFrame(hGoblin_, "root");
	if (root >= 0)
	{
		MV1SetFrameUserLocalMatrix(hGoblin_, root, MGetRotY(ROOT_ROT_Y));
	}

	MV1SetScale(hGoblin_, VGet(MODEL_SCALE, MODEL_SCALE, MODEL_SCALE));
	MV1SetPosition(hGoblin_, pos_);
	MV1SetRotationXYZ(hGoblin_, VGet(0.0f, DirectX::XMConvertToRadians(rotY_), 0.0f));

	InitAnimation();
}

Goblin::~Goblin()
{
	if (currentAnimIndex_ >= 0)
	{
		MV1DetachAnim(hGoblin_, currentAnimIndex_);
		currentAnimIndex_ = -1;
	}

	if (hGoblin_ >= 0)
	{
		MV1DeleteModel(hGoblin_);
		hGoblin_ = -1;
	}
	if (hIdleAnim_ >= 0)
	{
		MV1DeleteModel(hIdleAnim_);
		hIdleAnim_ = -1;
	}
	if (hWalkAnim_ >= 0)
	{
		MV1DeleteModel(hWalkAnim_);
		hWalkAnim_ = -1;
	}
}

void Goblin::SetTerritory(VECTOR center, float radius)
{
	territoryCenter_ = center;
	territoryRadius_ = radius;
	pos_ = center;
	targetPos_ = center;
	waitTimer_ = RandomRange(WAIT_TIME_MIN, WAIT_TIME_MAX);
	ChangeAnimation(GOBLIN_IDLE);
}

void Goblin::InitAnimation()
{
	ChangeAnimation(GOBLIN_IDLE);
}

void Goblin::ChangeAnimation(GOBLIN_STATE newState)
{
	if (state_ == newState && currentAnimIndex_ >= 0)
	{
		return;
	}

	if (currentAnimIndex_ >= 0)
	{
		MV1DetachAnim(hGoblin_, currentAnimIndex_);
		currentAnimIndex_ = -1;
	}

	state_ = newState;
	currentAnimTime_ = 0.0f;

	int hAnim = (state_ == GOBLIN_WALK) ? hWalkAnim_ : hIdleAnim_;
	currentAnimIndex_ = MV1AttachAnim(hGoblin_, 0, hAnim);
	MV1SetAttachAnimTime(hGoblin_, currentAnimIndex_, currentAnimTime_);
}

void Goblin::UpdateAnimation()
{
	if (currentAnimIndex_ < 0)
	{
		return;
	}

	float totalTime = MV1GetAttachAnimTotalTime(hGoblin_, currentAnimIndex_);
	if (totalTime <= 0.0f)
	{
		return;
	}

	currentAnimTime_ = fmodf(currentAnimTime_ + Time::DeltaTime() * 60.0f, totalTime);
	MV1SetAttachAnimTime(hGoblin_, currentAnimIndex_, currentAnimTime_);
}

void Goblin::UpdateIdle(float dt)
{
	waitTimer_ -= dt;
	if (waitTimer_ <= 0.0f)
	{
		ChooseNewTarget();
		ChangeAnimation(GOBLIN_WALK);
	}
}

void Goblin::UpdateWalk(float dt)
{
	moveTimer_ -= dt;

	VECTOR toTarget = VSub(targetPos_, pos_);
	toTarget.y = 0.0f;

	float distance = sqrtf(toTarget.x * toTarget.x + toTarget.z * toTarget.z);
	if (distance <= ARRIVE_DISTANCE || moveTimer_ <= 0.0f)
	{
		waitTimer_ = RandomRange(WAIT_TIME_MIN, WAIT_TIME_MAX);
		ChangeAnimation(GOBLIN_IDLE);
		return;
	}

	VECTOR targetDir = VScale(toTarget, 1.0f / distance);
	RotateToward(targetDir, dt);

	float rad = DirectX::XMConvertToRadians(rotY_);
	dir_ = VGet(sinf(rad), 0.0f, cosf(rad));
	pos_ = VAdd(pos_, VScale(dir_, speed_ * dt));

	VECTOR fromCenter = VSub(pos_, territoryCenter_);
	fromCenter.y = 0.0f;
	float fromCenterLen = sqrtf(fromCenter.x * fromCenter.x + fromCenter.z * fromCenter.z);
	if (fromCenterLen > territoryRadius_)
	{
		VECTOR backDir = VScale(fromCenter, 1.0f / fromCenterLen);
		pos_ = VAdd(territoryCenter_, VScale(backDir, territoryRadius_));
		ChooseNewTarget();
	}
}

void Goblin::ChooseNewTarget()
{
	float angle = RandomRange(0.0f, DX_TWO_PI_F);
	float radiusRate = RandomRange(0.0f, 1.0f);
	float radius = territoryRadius_ * sqrtf(radiusRate);

	targetPos_ = VGet(
		territoryCenter_.x + sinf(angle) * radius,
		territoryCenter_.y,
		territoryCenter_.z + cosf(angle) * radius
	);

	moveTimer_ = RandomRange(MOVE_TIME_MIN, MOVE_TIME_MAX);
}

void Goblin::RotateToward(VECTOR targetDir, float dt)
{
	float targetRotY = DirectX::XMConvertToDegrees(atan2f(targetDir.x, targetDir.z));
	float diff = targetRotY - rotY_;

	while (diff > 180.0f)
	{
		diff -= 360.0f;
	}
	while (diff < -180.0f)
	{
		diff += 360.0f;
	}

	float rotStep = rotYSpeed_ * dt;
	if (fabsf(diff) <= rotStep)
	{
		rotY_ = targetRotY;
	}
	else if (diff > 0.0f)
	{
		rotY_ += rotStep;
	}
	else
	{
		rotY_ -= rotStep;
	}
}

float Goblin::RandomRange(float minValue, float maxValue)
{
	float rate = static_cast<float>(GetRand(10000)) / 10000.0f;
	return minValue + (maxValue - minValue) * rate;
}

void Goblin::Update()
{
	float dt = Time::DeltaTime();

	if (state_ == GOBLIN_IDLE)
	{
		UpdateIdle(dt);
	}
	else if (state_ == GOBLIN_WALK)
	{
		UpdateWalk(dt);
	}

	UpdateAnimation();

	MV1SetPosition(hGoblin_, pos_);
	MV1SetRotationXYZ(hGoblin_, VGet(0.0f, DirectX::XMConvertToRadians(rotY_), 0.0f));
}

void Goblin::Draw()
{
	MV1DrawModel(hGoblin_);
}
