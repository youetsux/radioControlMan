#include "PlayScene.h"
#include <DxLib.h>
#include "../Ground.h"
#include "../Player.h"

PlayScene::PlayScene()
{
	//new Ground();
	new Player();
}

PlayScene::~PlayScene()
{
}

void PlayScene::Update()
{
	if (CheckHitKey(KEY_INPUT_T)) {
		SceneManager::ChangeScene("TITLE");
	}
}

void PlayScene::Draw()
{
	// カメラ設定（位置, 注視点）
	SetCameraPositionAndTarget_UpVecY(
		VGet(0.0f, 10.0f, -10.0f),
		VGet(0.0f, 0.0f, 0.0f)
	);
	SetCameraNearFar(0.1f, 1000.0f);

	DrawString(0, 0, "PLAY SCENE", GetColor(255, 255, 255));
	DrawString(100, 400, "Push [T]Key To Title", GetColor(255, 255, 255));
	
}
