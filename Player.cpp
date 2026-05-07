#include "Player.h"
#include "Camera.h"
#include "Library/Input.h"	
#include "Library/Time.h"
#include <DxLib.h>
#include <DirectXMath.h>
namespace
{
	float MODEL_SCALE = 0.01f; //xyzのスケールを同じにするための定数
	float INIT_ROT_Y = 180.0f; //初期のY軸回転角
	float ROT_SPEED = 180.0f; //回転速度
	float MOVE_SPEED = 5.0f; //移動速度
	VECTOR INIT_POS = VGet(0.0f, 0.0f, 0.0f); //初期位置
	VECTOR INIT_DIR = VGet(0.0f, 0.0f, 1.0f); //初期の進行方向

}

void Player::InitAnimation()
{
	MV1SetScale(hPlayer_, VGet(MODEL_SCALE, MODEL_SCALE, MODEL_SCALE));
	currentAnimIndex_ = MV1AttachAnim(hPlayer_, 0);
}

void Player::ChangeAnimation(PLAYER_STATE newState)
{
	MV1DetachAnim(hPlayer_, currentAnimIndex_);
	state_ = newState;
	hPlayer_ = (newState == RUN) ? hRun_ : hIdle_;
	MV1SetScale(hPlayer_, VGet(MODEL_SCALE, MODEL_SCALE, MODEL_SCALE));
	currentAnimTime_ = 0.0f;
	currentAnimIndex_ = MV1AttachAnim(hPlayer_, 0);
}

void Player::UpdateAnimation()
{
	float totalTime = MV1GetAttachAnimTotalTime(hPlayer_, currentAnimIndex_);
	currentAnimTime_ = fmod(currentAnimTime_ + Time::DeltaTime() * 60.0f, totalTime);
	MV1SetAttachAnimTime(hPlayer_, currentAnimIndex_, currentAnimTime_);
}



Player::Player()
	: GameObject(), 
	dir_(INIT_DIR), 
	pos_(INIT_POS), 
	speed_(MOVE_SPEED), 
	rotY_(0.0f), 
	rotYSpeed_(ROT_SPEED),
	currentAnimTime_(0.0f), 
	state_(IDLE)
{
	hIdle_ = MV1LoadModel("Assets/Idle.mv1");// アニメーション付きモデルを読み込む
	hRun_ = MV1LoadModel("Assets/Running.mv1");// アニメーション付きモデルを読み込む
	hPlayer_ = hIdle_;// 最初はIDLE状態のモデルを使用
	InitAnimation();
}

Player::~Player()
{
	MV1DeleteModel(hIdle_);
	MV1DeleteModel(hRun_);
}

void Player::Update()
{
	float dt = Time::DeltaTime();

	// 左右回転
	if (Input::IsKeepKeyDown(KEY_INPUT_A))
	{
		rotY_ -= rotYSpeed_ * dt;// 左回転
	}
	if (Input::IsKeepKeyDown(KEY_INPUT_D))
	{
		rotY_ += rotYSpeed_ * dt;// 右回転
	}

	// 進行方向を更新
	float rad = DirectX::XMConvertToRadians(rotY_);// Y軸回転角をラジアンに変換
	dir_ = VGet(sinf(rad), 0.0f, cosf(rad));// 進行方向を更新

	// 前進・後退
	if (Input::IsKeepKeyDown(KEY_INPUT_W))
	{
		pos_ = VAdd(pos_, VScale(dir_, speed_ * dt));
	}
	if (Input::IsKeepKeyDown(KEY_INPUT_S))
	{
		pos_ = VAdd(pos_, VScale(dir_, -speed_ * 0.5f * dt));
	}

	// 状態更新
	bool moving = Input::IsKeepKeyDown(KEY_INPUT_W) || Input::IsKeepKeyDown(KEY_INPUT_S) || Input::IsKeepKeyDown(KEY_INPUT_A) || Input::IsKeepKeyDown(KEY_INPUT_D);
	if (moving && state_ == IDLE)
	{
		ChangeAnimation(RUN);
	}
	else if (!moving && state_ == RUN)
	{
		ChangeAnimation(IDLE);
	}

	MV1SetPosition(hPlayer_, pos_);
	MV1SetRotationXYZ(hPlayer_, VGet(0.0f, DirectX::XMConvertToRadians(INIT_ROT_Y + rotY_), 0.0f));

	UpdateAnimation();

	Camera::Update(pos_, dir_);
}

void Player::Draw()
{
	VECTOR pos = MV1GetPosition(hPlayer_);
	VECTOR scale = MV1GetScale(hPlayer_);
	MV1DrawModel(hPlayer_);
}


