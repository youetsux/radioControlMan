#pragma once
#include "./Library/GameObject.h"
class Ground :
    public GameObject
{
public:
	Ground();
	~Ground();
	void Update() override;
	void Draw() override;
private:
	int hTexImage;
	WORD index[6];
	VERTEX3D v[4];
};

