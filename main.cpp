#include <easyx.h>
#include <string>
#include "Animation.h"
#include "common.h"
#include "Player.h"
#include "Enemy.h"
#include "Bullet.h"
#include "Atlas.h"
#include "Button.h"
#include "StartGameButton.h"
#include "QuitGameButton.h"
#include <vector>
using namespace std;

const int PLAYER_ANIM_NUM = 6;//动画帧总数常量

Atlas* atlas_player_left = nullptr;
Atlas* atlas_player_right = nullptr;
Atlas* atlas_enemy_left = nullptr;
Atlas* atlas_enemy_right = nullptr;


//生成新敌人
void TryGenerateEnemy(vector<Enemy*>& enemy_list)
{
	const int INTERVAL = 100;
	static int counter = 0;
	if ((++counter) % INTERVAL==0)
		enemy_list.push_back(new Enemy());
}

//更新子弹位置
void UpdateBullets(vector<Bullet>& bullet_list, const Player& player)
{
	const double RADIAL_SPEED=0.0045;                             //径向波动速读,控制子弹环“收缩 - 扩张”的快慢
	const double TANGENT_SPEED = 0.0045;                          //切向波动速度,控制整个子弹环绕玩家旋转的快慢
	double radian_interval = 2 * 3.1415926 / bullet_list.size();  //将 2π 弧度（360°）平均分配给每一颗子弹，保证子弹均匀分布在圆环上
	POINT player_pos = player.GetPosition();
	double radius = 100 + 25 * sin(GetTickCount() * RADIAL_SPEED);//计算当前帧弹幕环的半径，基础半径 100 像素，叠加 25 像素振幅的正弦波动，通过GetTickCount()（系统开机到当前的毫秒数）实现随时间的动态伸缩。
	for (size_t i = 0; i < bullet_list.size(); i++)
	{
		double radian = GetTickCount() * TANGENT_SPEED + radian_interval * i;
		bullet_list[i].pos.x = player_pos.x + player.FRAME_WIDTH / 2 + (int)(radius * cos(radian));
		bullet_list[i].pos.y = player_pos.y + player.FRAME_HEIGHT / 2 + (int)(radius * sin(radian));
	}
}

//绘制玩家得分
void DrawPlayerScore(int score)
{
	static TCHAR text[64];
	_stprintf_s(text, _T("当前玩家得分：%d"), score);

	setbkmode(TRANSPARENT);
	settextcolor(RGB(255, 85, 185));
	outtextxy(10, 10, text);
}

int main()
{
	// 步骤1：初始化图形窗口（1280x720）
	initgraph(WINDOW_WIDTH, WINDOW_HEIGHT);

	atlas_player_left = new Atlas(_T("img/player_left_%d.png"), 6);
	atlas_player_right = new Atlas(_T("img/player_right_%d.png"), 6);
	atlas_enemy_left = new Atlas(_T("img/enemy_left_%d.png"), 6);
	atlas_enemy_right = new Atlas(_T("img/enemy_right_%d.png"), 6);

	mciSendString(_T("open mus/bgm.mp3 alias bgm"), NULL, 0, NULL);//加载背景音乐，命名为bgm
	mciSendString(_T("open mus/hit.wav alias hit"), NULL, 0, NULL);//加载打击音乐，命名为hit
	
	

	

	int score = 0;
	Player player;
	ExMessage msg;
	IMAGE img_menu;//开始界面背景图
	IMAGE img_background;//游戏背景图
	vector<Enemy*>enemy_list;
	vector<Bullet>bullet_list(3);

	RECT region_btn_start_game, region_btn_quit_game;//按钮区域
	//定义按钮位置
	region_btn_start_game.left = (WINDOW_WIDTH - BUTTON_WIDTH) / 2;
	region_btn_start_game.right = region_btn_start_game.left + BUTTON_WIDTH;
	region_btn_start_game.top = 430;
	region_btn_start_game.bottom = region_btn_start_game.top + BUTTON_HEIGHT;

	region_btn_quit_game.left = (WINDOW_WIDTH - BUTTON_WIDTH) / 2;
	region_btn_quit_game.right = region_btn_quit_game.left + BUTTON_WIDTH;
	region_btn_quit_game.top = 550;
	region_btn_quit_game.bottom = region_btn_quit_game.top + BUTTON_HEIGHT;

	StartGameButton btn_start_game = StartGameButton(region_btn_start_game, _T("img/ui_start_idle.png"), 
		_T("img/ui_start_hovered.png"), _T("img/ui_start_pushed.png"));
	QuitGameButton btn_quit_game = QuitGameButton(region_btn_quit_game, _T("img/ui_quit_idle.png"),
		_T("img/ui_quit_hovered.png"), _T("img/ui_quit_pushed.png"));

	// 步骤2：加载背景
	loadimage(&img_menu, _T("img/menu.png"));
	loadimage(&img_background, _T("img/background.png"));
	
	// 步骤3：开启双缓冲（防止渲染闪烁）
	BeginBatchDraw();

	// 步骤4：游戏主循环（只要running=true，就一直执行）
	while (running)
	{
		// ========== 第一步：计算每帧耗时（用于帧率控制） ==========
		DWORD start_time = GetTickCount();

		// ========== 第二步：处理键盘输入 ==========
		while (peekmessage(&msg))
		{
			if(is_game_started)
				player.ProcessEvent(msg);
			else
			{
				btn_start_game.ProcessEvent(msg);
				btn_quit_game.ProcessEvent(msg);
			}
		}
		
		if (is_game_started)
		{
			player.Move();
			UpdateBullets(bullet_list, player);
			TryGenerateEnemy(enemy_list);
			for (Enemy* enemy : enemy_list)
				enemy->Move(player);

			//检测敌人和玩家的碰撞
			for (Enemy* enemy : enemy_list)
			{
				if (enemy->CheckPlayerCollision(player))
				{
					static TCHAR text[128];
					_stprintf_s(text, _T("最终得分：%d!"), score);
					MessageBox(GetHWnd(), text, _T("游戏结束"), MB_OK);
					running = false;
					break;
				}
			}

			//检测子弹和敌人的碰撞
			for (Enemy* enemy : enemy_list)
			{
				for (const Bullet& bullet : bullet_list)
				{
					if (enemy->CheckBulletCollision(bullet))
					{
						mciSendString(_T("play hit from 0"), NULL, 0, NULL);//播放打击音效
						enemy->Hurt();
						score++;
					}
				}
			}

			//清除生命值归零的敌人
			for (size_t i = 0; i < enemy_list.size(); i++)
			{
				Enemy* enemy = enemy_list[i];
				if (!enemy->CheckAlive())
				{
					swap(enemy_list[i], enemy_list.back());
					enemy_list.pop_back();
					delete enemy;
				}
			}
		}

		// ========== 第四步：渲染画面 ==========
		cleardevice();// 清空上一帧画面

		if (is_game_started)
		{
			putimage(0, 0, &img_background);// 画背景
			player.Draw(1000 / 144);
			for (Enemy* enemy : enemy_list)
				enemy->Draw(1000 / 144);
			for (const Bullet& bullet : bullet_list)
				bullet.Draw();
			DrawPlayerScore(score);
		}
		else
		{
			putimage(0, 0, &img_menu);
			btn_start_game.Draw();
			btn_quit_game.Draw();
		}

		FlushBatchDraw();// 双缓冲刷新（把画面输出到窗口）

		// ========== 第五步：帧率控制（保证144帧/秒） ==========
		DWORD end_time = GetTickCount();
		DWORD delta_time = end_time - start_time;
		if (delta_time < 1000 / 144)
		{
			Sleep(1000 / 144 - delta_time);
		}
	}

	delete atlas_player_left;
	delete atlas_player_right;
	delete atlas_enemy_left;
	delete atlas_enemy_right;

	EndBatchDraw();
	return 0;
}