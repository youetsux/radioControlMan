#include "PlayScene.h"
#include <DxLib.h>
#include "../Ground.h"
#include "../Player.h"
#include "../Camera.h"
#include "../Goblin.h"

PlayScene::PlayScene()
{
	SetUseLighting(TRUE);

	// 環境光：影側も少し見えるようにする
	SetGlobalAmbientLight(GetColorF(0.5f, 0.5f, 0.5f, 1.0f));

	// 平行光：斜め上から照らす
	SetLightEnable(TRUE);
	ChangeLightTypeDir(VGet(-0.5f, -1.0f, 0.5f));
	SetLightDifColor(GetColorF(1.0f, 1.0f, 1.0f, 1.0f));

	new Ground();
	new Player();
	new Goblin();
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
