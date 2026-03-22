#pragma once
#include <easyx.h>
#include <iostream>
using namespace std;

class Button
{
public:
	Button(RECT rect, LPCTSTR path_img_idle, LPCTSTR path_img_hovered, LPCTSTR path_img_pushed); 
	~Button();
	void ProcessEvent(const ExMessage& msg);
	void Draw();

protected:
	virtual void OnClick() = 0;

private:
	enum class Status//按钮状态
	{
		Idle = 0,
		Hovered,
		Pushed
	};

private:
	RECT region;//描述位置和大小 表示一个矩形区域
	IMAGE img_idle;//默认
	IMAGE img_hovered;//悬停
	IMAGE img_pushed;//按下
	Status status = Status::Idle;

private:
	bool CheckCursorHit(int x, int y);//检测鼠标点击
};
