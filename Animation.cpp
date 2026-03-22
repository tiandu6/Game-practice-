#include"Animation.h"
#include"common.h"


Animation::Animation(Atlas* atlas,int interval)//帧间隔时间
{
	anim_atlas = atlas;
	interval_ms = interval;
}

Animation::~Animation() = default;

//播放动画函数
void Animation::Play(int x,int y,int delta)//delta表示距离上次调用Play函数时间过去了多久
{
	timer += delta;
	if (timer >= interval_ms)
	{
		//如果计时器达到帧间隔 动画帧索引就加1 切换图片到下一帧
		idx_frame = (idx_frame + 1) % anim_atlas->frame_list.size();
		timer = 0;
	}

	putimage_alpha(x, y, anim_atlas->frame_list[idx_frame]);
}