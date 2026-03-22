#pragma once
#include <iostream>
#include <easyx.h>
#include "Animation.h"
#include "common.h"
#include "Bullet.h"
#include "Player.h"
using namespace std;
class Enemy
{
public:
	Enemy();
	~Enemy();
	bool CheckBulletCollision(const Bullet& bullet);
	bool CheckPlayerCollision(const Player& player);
	void Move(const Player& player);
	void Draw(int delta);
	void Hurt();
	bool CheckAlive();
	
private:
	//// 角色配置：尺寸、移动速度
	const int FRAME_WIDTH = 80;//宽度
	const int FRAME_HEIGHT = 80;//高度
	const int SHADOW_WIDTH = 48;//阴影宽度
	const int SPEED = 2;//移动速度

	IMAGE img_shadow;//阴影图
	Animation* anim_left;
	Animation* anim_right;
	POINT pos = { 0,0 };//位置 初始为（x=0,y=0）
	bool facing_left = false;
	bool alive = true;
};