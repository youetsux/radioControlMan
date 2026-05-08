#pragma once
#include "Library/GameObject.h"

/// <summary>
/// ゴブリンの状態
/// </summary>
enum GOBLIN_STATE
{
	GOBLIN_IDLE,
	GOBLIN_WALK,
	MAX_GOBLIN_STATE
};

class Goblin :
	public GameObject
{
public:
	Goblin();
	~Goblin();
	void Update() override;
	void Draw() override;

	/// <summary>
	/// テリトリーの中心と半径を設定する
	/// </summary>
	void SetTerritory(VECTOR center, float radius);

private:
	int hGoblin_;          // ゴブリン本体モデル
	int hIdleAnim_;        // IDLEアニメーションモデル
	int hWalkAnim_;        // WALKアニメーションモデル
	int currentAnimIndex_; // 現在アタッチしているアニメーション番号

	VECTOR pos_;           // 位置
	VECTOR dir_;           // 進行方向
	VECTOR territoryCenter_; // テリトリー中心
	VECTOR targetPos_;     // 移動目標位置

	float territoryRadius_; // テリトリー半径
	float speed_;          // 移動速度
	float rotY_;           // Y軸回転角（度数法）
	float rotYSpeed_;      // Y軸回転速度（度/秒）
	float currentAnimTime_; // 現在のアニメーション時間
	float waitTimer_;      // 待機時間
	float moveTimer_;      // 目標変更までの時間
	GOBLIN_STATE state_;   // 現在の状態

private:
	void InitAnimation();
	void ChangeAnimation(GOBLIN_STATE newState);
	void UpdateAnimation();
	void UpdateIdle(float dt);
	void UpdateWalk(float dt);
	void ChooseNewTarget();
	void RotateToward(VECTOR targetDir, float dt);
	float RandomRange(float minValue, float maxValue);
};
