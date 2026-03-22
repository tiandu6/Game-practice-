#pragma once
#include <iostream>
#include <easyx.h>
#include <vector>
using namespace std;

class Atlas
{
public:
	Atlas(LPCTSTR path, int num);
	~Atlas();

public:
	vector<IMAGE*>frame_list;



};