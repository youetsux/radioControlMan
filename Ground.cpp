#include "Ground.h"

Ground::Ground()
	: GameObject()
{
	hTexImage = LoadGraph("Assets//Texture5.png");

	// 左上
	v[0].pos = VGet(-50.0f, 0.0f, 50.0f);
	v[0].u = 0.0f;
	v[0].v = 0.0f;

	// 右上
	v[1].pos = VGet(50.0f, 0.0f, 50.0f);
	v[1].u = 1.0f;
	v[1].v = 0.0f;

	// 左下
	v[2].pos = VGet(-50.0f, 0.0f, -50.0f);
	v[2].u = 0.0f;
	v[2].v = 1.0f;

	// 右下
	v[3].pos = VGet(50.0f, 0.0f, -50.0f);
	v[3].u = 1.0f;
	v[3].v = 1.0f;

	// 色
	for (int i = 0; i < 4; i++)
	{
		v[i].dif = GetColorU8(255, 255, 255, 255);
		v[i].spc = GetColorU8(0, 0, 0, 0);
		v[i].norm = VGet(0.0f, 1.0f, 0.0f);
	}

	// 四角形を三角形2枚で描画
	WORD temp[6] = { 0, 2, 1, 1, 2, 3 };
	std::copy(std::begin(temp), std::end(temp), index);


}

Ground::~Ground()
{
}

void Ground::Update()
{
}

void Ground::Draw()
{
	SetUseBackCulling(FALSE);
	DrawPolygonIndexed3D(v, 4, index, 2, hTexImage, TRUE);
	SetUseBackCulling(TRUE);
}
