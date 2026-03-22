#pragma once
#include <iostream>
#include <easyx.h>
#include "Animation.h"
#include "common.h"
using namespace std;
class Player
{
public:
	const int FRAME_WIDTH = 80;//玩家宽度
	const int FRAME_HEIGHT = 80;//玩家高度
	
	Player();
	~Player();
	void ProcessEvent(const ExMessage& msg);//处理玩家的操作消息
	void Move();//处理玩家移动
	void Draw(int delta);//绘制玩家
	const POINT& GetPosition() const;

private:
	const int SHADOW_WIDTH = 32;//阴影宽度
	const int SPEED = 3;//角色移动速度

	IMAGE img_shadow;//阴影图
	Animation *anim_left;
	Animation *anim_right;
	POINT pos = { 500,500 };// 角色位置 初始为（x=500,y=500）
	
	//确保角色在每一游戏帧中移动相同距离
	// 移动状态标记（记录键盘↑↓←→是否按下）
	bool is_move_up = false;
	bool is_move_down = false;
	bool is_move_left = false;
	bool is_move_right = false;
};