#pragma once
#include <easyx.h>
#include "Atlas.h"

void putimage_alpha(int x, int y, IMAGE* img);

#pragma comment(lib,"MSIMG32.LIB")
#pragma comment(lib,"Winmm.lib")

// ´°¿Ú³ß´ç
const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;

const int BUTTON_WIDTH = 192;
const int BUTTON_HEIGHT = 75;

extern bool running;
extern bool is_game_started;


extern Atlas* atlas_player_left;
extern Atlas* atlas_player_right;
extern Atlas* atlas_enemy_left;
extern Atlas* atlas_enemy_right;