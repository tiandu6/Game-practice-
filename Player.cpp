#include "Player.h"

Player:: Player()
{
	loadimage(&img_shadow, _T("img/shadow_player.png"));
	anim_left = new Animation(atlas_player_left , 45);//帧间隔为45ms
	anim_right=new Animation(atlas_player_right, 45);
}

Player::~Player()
{
	delete anim_left;
	delete anim_right;
}

void Player::ProcessEvent(const ExMessage& msg)
{
	if (msg.message == WM_KEYDOWN)
	{
		switch (msg.vkcode)
		{
		case VK_UP:
			is_move_up = true;
			break;
		case VK_DOWN:
			is_move_down = true;
			break;
		case VK_LEFT:
			is_move_left = true;
			break;
		case VK_RIGHT:
			is_move_right = true;
			break;
		}
	}
	else if (msg.message == WM_KEYUP)
	{
		switch (msg.vkcode)
		{
		case VK_UP:
			is_move_up = false;
			break;
		case VK_DOWN:
			is_move_down = false;
			break;
		case VK_LEFT:
			is_move_left = false;
			break;
		case VK_RIGHT:
			is_move_right = false;
			break;
		}
	}
}

void Player::Move()
{
	// ========== 第三步：计算角色移动 ==========
		//实现斜向移动时速度恒定

	// 1. 计算移动方向（x轴：右=1，左=-1，不动=0；y轴：下=1，上=-1，不动=0）
	int dir_x = is_move_right - is_move_left;
	int dir_y = is_move_down - is_move_up;

	// 2. 归一化方向（解决斜向移动速度过快的问题）
	double len_dir = sqrt(dir_x * dir_x + dir_y * dir_y);
	if (len_dir != 0)
	{
		double normalized_x = dir_x / len_dir;
		double normalized_y = dir_y / len_dir;
		pos.x += (int)(SPEED * normalized_x);
		pos.y += (int)(SPEED * normalized_y);
	}

	// 3. 边界检测（角色不走出窗口）
	if (pos.x < 0)
		pos.x = 0;
	if (pos.y < 0)
		pos.y = 0;
	if (pos.x + FRAME_WIDTH > WINDOW_WIDTH)
		pos.x = WINDOW_WIDTH - FRAME_WIDTH;
	if (pos.y + FRAME_HEIGHT > WINDOW_HEIGHT)
		pos.y = WINDOW_HEIGHT - FRAME_HEIGHT;
}

void Player::Draw(int delta)
{
	// 1. 渲染角色阴影（位置在角色脚下）
	int pos_shadow_x = pos.x + (FRAME_WIDTH / 2 - SHADOW_WIDTH / 2);
	int pos_shadow_y = pos.y + FRAME_HEIGHT - 8;
	putimage_alpha(pos_shadow_x, pos_shadow_y, &img_shadow);

	// 2. 判断角色朝向（左/右）
	static bool facing_left = false;
	int dir_x = is_move_right - is_move_left;
	if (dir_x < 0)
		facing_left = true;
	else if (dir_x > 0)
		facing_left = false;

	// 3. 播放对应方向的动画（delta是每帧耗时，用于动画计时）
	if (facing_left)
		anim_left->Play(pos.x, pos.y, delta);
	else
		anim_right->Play(pos.x, pos.y, delta);
}

const POINT& Player::GetPosition() const
{
	return pos;
}