#include "StartGameButton.h"

StartGameButton::StartGameButton(RECT rect, LPCTSTR path_img_idle, LPCTSTR path_img_hovered, LPCTSTR path_img_pushed)
	:Button(rect, path_img_idle, path_img_hovered, path_img_pushed) //显式调用父类 Button 的构造函数。
{

}

StartGameButton::~StartGameButton() = default;

void StartGameButton::OnClick()
{
	is_game_started = true;
	
	mciSendString(_T("play bgm repeat from 0"), NULL, 0, NULL);//播放bgm
}