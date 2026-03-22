#include "Enemy.h"

Enemy::Enemy()
{
	loadimage(&img_shadow, _T("img/shadow_enemy.png"));
	anim_left = new Animation(atlas_enemy_left, 45);//帧间隔为45ms
	anim_right = new Animation(atlas_enemy_right, 45);

	//敌人生成边界
	enum class SpawnEdge
	{
		Up = 0,
		Down,
		Left,
		Right
	};

	//将敌人放置在地图外边界处的随机位置
	SpawnEdge edge = (SpawnEdge)(rand() % 4);
	switch (edge)
	{
	case SpawnEdge::Up:
		pos.x = rand() % WINDOW_WIDTH;
		pos.y = -FRAME_HEIGHT;
		break;
	case SpawnEdge::Down:
		pos.x = rand() % WINDOW_WIDTH;
		pos.y =WINDOW_HEIGHT;
		break;
	case SpawnEdge::Left:
		pos.x = -FRAME_WIDTH;
		pos.y = rand() % WINDOW_HEIGHT;
		break;
	case SpawnEdge::Right:
		pos.x = WINDOW_WIDTH;
		pos.y = rand() % WINDOW_HEIGHT;
		break;
	default:
		break;
	}
}

Enemy::~Enemy()
{
	delete anim_left;
	delete anim_right;
}

bool Enemy::CheckBulletCollision(const Bullet& bullet)
{
	//将子弹等效成点，判断点是否在敌人矩形内
	bool is_overlap_x = bullet.pos.x >= pos.x && bullet.pos.x <= pos.x + FRAME_WIDTH;
	bool is_overlap_y = bullet.pos.y >= pos.y && bullet.pos.y <= pos.y + FRAME_HEIGHT;
	return is_overlap_x && is_overlap_y;
}

bool Enemy::CheckPlayerCollision(const Player& player)
{
	//将敌人中心位置等效成一个点，判断点是否在玩家矩阵内
	POINT check_position = { pos.x + FRAME_WIDTH / 2,pos.y + FRAME_HEIGHT / 2 };
	bool is_overlap_x = check_position.x >= player.GetPosition().x && check_position.x <= player.GetPosition().x + player.FRAME_WIDTH;
	bool is_overlap_y = check_position.y >= player.GetPosition().y && check_position.y <= player.GetPosition().y + player.FRAME_HEIGHT;
	return is_overlap_x && is_overlap_y;
}

void Enemy::Move(const Player& player)
{
	// 1. 计算移动方向
	const POINT& player_pos = player.GetPosition();
	int dir_x = player_pos.x - pos.x;
	int dir_y = player_pos.y - pos.y;
	// 2. 归一化方向（解决斜向移动速度过快的问题）
	double len_dir = sqrt(dir_x * dir_x + dir_y * dir_y);
	if (len_dir != 0)
	{
		double normalized_x = dir_x / len_dir;//cos
		double normalized_y = dir_y / len_dir;//sin
		pos.x += (int)(SPEED * normalized_x);
		pos.y += (int)(SPEED * normalized_y);
	}
	if (dir_x < 0)
		facing_left = true;
	else if (dir_x > 0)
		facing_left = false;
}

void Enemy::Draw(int delta)
{
	// 1. 渲染角色阴影（位置在角色脚下）
	int pos_shadow_x = pos.x + (FRAME_WIDTH / 2 - SHADOW_WIDTH / 2);
	int pos_shadow_y = pos.y + FRAME_HEIGHT - 35;
	putimage_alpha(pos_shadow_x, pos_shadow_y, &img_shadow);

	// 3. 播放对应方向的动画（delta是每帧耗时，用于动画计时）
	if (facing_left)
		anim_left->Play(pos.x, pos.y, delta);
	else
		anim_right->Play(pos.x, pos.y, delta);
}

void Enemy::Hurt()
{
	alive = false;//一击必杀
}

bool Enemy::CheckAlive()
{
	return alive;
}