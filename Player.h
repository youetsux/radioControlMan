#pragma once
#include "Library/GameObject.h"

enum PLAYER_STATE
{
	IDLE,
	RUN,
	MAX_PLAYER_STATE
};

class Player :
	public GameObject
{
public:
	Player();
	~Player();
	void Update() override;
	void Draw() override;
private:
	int hPlayer_; // 現在のモデルハンドル
	int hIdle_;   // IDLEモデルハンドル
	int hRun_;    // RUNモデルハンドル
	VECTOR dir_; // 進行方向
	VECTOR pos_; // 位置
	float speed_; // 移動速度
	float rotY_;  // Y軸回転角
	float rotYSpeed_; // Y軸回転速度
	float currentAnimTime_; // 現在のアニメーション時間
	PLAYER_STATE state_;     // プレイヤーの状態
	int currentAnimIndex_; // 現在のアニメーションインデックス
private:
	void InitAnimation();
	void ChangeAnimation(PLAYER_STATE newState);
	void UpdateAnimation();
};

