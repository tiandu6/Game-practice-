#pragma once
#include <iostream>
#include "Button.h"
#include "common.h"
using namespace std;

class QuitGameButton :public Button
{
public:
	QuitGameButton(RECT rect, LPCTSTR path_img_idle, LPCTSTR path_img_hovered, LPCTSTR path_img_pushed);
	~QuitGameButton();

protected:
	void OnClick();
};

