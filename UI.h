#ifndef UI_H_INCLUDED
#define UI_H_INCLUDED

#include <allegro5/bitmap.h>
#include <vector>
#include <tuple>
#include "./shapes/Point.h"

class UI
{
public:
	UI() {}
	void init();
	void update();
	void draw();
	void menu();
	
	void draw_orders();  // 訂單
	static void draw_stars(int count, int cx, int cy, int size, int spacing);
	void draw_result();  // 關卡結算畫面
	void draw_settings(); // 音量與互動提示設定畫面
private:
	
	ALLEGRO_BITMAP *love;
	
};

#endif
