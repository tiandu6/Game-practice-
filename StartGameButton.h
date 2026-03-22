#pragma once
#include <iostream>
#include "Button.h"
#include "common.h"
using namespace std;

class StartGameButton:public Button
{
public:
	StartGameButton(RECT rect, LPCTSTR path_img_idle, LPCTSTR path_img_hovered, LPCTSTR path_img_pushed);
	~StartGameButton();

protected:
	void OnClick();
};
