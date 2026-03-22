#pragma once
#include <iostream>
#include <easyx.h>
#include <vector>
#include "Atlas.h"
using namespace std;

class Animation
{
public:
	Animation(Atlas* atlas, int interval);
	~Animation();
	void Play(int x, int y ,int delta);

private:
	int timer = 0;//动画计时器
	int idx_frame = 0;//动画帧索引
	int interval_ms = 0;
	
	Atlas* anim_atlas;
};
