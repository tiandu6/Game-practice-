#include "QuitGameButton.h"

QuitGameButton::QuitGameButton(RECT rect, LPCTSTR path_img_idle, LPCTSTR path_img_hovered, LPCTSTR path_img_pushed)
	:Button(rect, path_img_idle, path_img_hovered, path_img_pushed) //显式调用父类 Button 的构造函数。
{

}

QuitGameButton::~QuitGameButton() = default;

void QuitGameButton::OnClick()
{
	is_game_started = false;
	running = false;
}