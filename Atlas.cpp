#include "Atlas.h"

//加载所有帧图片到frame_list数组
Atlas::Atlas(LPCTSTR path, int num)//图片路径模板、帧数
{
	TCHAR path_file[256];//字符数组
	for (size_t i = 0; i < num; i++)
	{
		_stprintf_s(path_file, path, i);

		IMAGE* frame = new IMAGE();
		loadimage(frame, path_file);
		frame_list.push_back(frame);
	}
}

Atlas::~Atlas()
{
	for (size_t i = 0; i < frame_list.size(); i++)
	{
		delete frame_list[i];
	}
}