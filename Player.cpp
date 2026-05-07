#include "Player.h"
#include "Library/Input.h"
#include <DxLib.h>

Player::Player()
	: GameObject()
{
	hPlayer = MV1LoadModel("Assets/Idle.mv1");
	if (hPlayer == -1) {
		printfDx("Idle.mv1 load failed\n");
		return;
	}
	//VECTOR minPos = MV1GetMeshMinPosition(hPlayer, 0);
	//VECTOR maxPos = MV1GetMeshMaxPosition(hPlayer, 0);
	//float height = maxPos.y - minPos.y;
	//float scale = 1.0f / (height / 2.0f);
	//MV1SetScale(hPlayer, VGet(scale, scale, scale));
	//MV1SetScale(hPlayer, VGet(10,10,10));
	MV1SetPosition(hPlayer, VGet(0.0f, 2.0f, 0.0f));
}

Player::~Player()
{
	MV1DeleteModel(hPlayer);
}

void Player::Update()
{
}

void Player::Draw()
{
	VECTOR pos = MV1GetPosition(hPlayer);
	VECTOR scale = MV1GetScale(hPlayer);
	printfDx("pos:(%.2f, %.2f, %.2f) scale:(%.2f, %.2f, %.2f)\n", pos.x, pos.y, pos.z, scale.x, scale.y, scale.z);
	MV1DrawModel(hPlayer);
}
