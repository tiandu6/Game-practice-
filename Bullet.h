#pragma once
#include <iostream>
#include <easyx.h>
using namespace std;

class Bullet
{
public:
	Bullet() = default;
	~Bullet() = default;
	void Draw() const;
	
	POINT pos = { 0,0 };
private:
	const int RADIUS = 10;//°ë¾¶
};