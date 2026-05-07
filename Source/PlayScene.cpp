#include "PlayScene.h"
#include <DxLib.h>
#include "../Ground.h"
#include "../Player.h"
#include "../Camera.h"

PlayScene::PlayScene()
{
	new Ground();
	new Player();
	Camera::Init();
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
	const char* modeStr[3] = { "FIXED", "TPS", "OTS" };
	int screenW, screenH;
	GetScreenState(&screenW, &screenH, nullptr);
	DrawString(screenW - 100, 10, modeStr[Camera::GetMode()], GetColor(255, 0, 0));
	DrawString(0, 0, "PLAY SCENE", GetColor(255, 255, 255));
	DrawString(100, 400, "Push [T]Key To Title", GetColor(255, 255, 255));
}
