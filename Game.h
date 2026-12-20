#ifndef GAME_H_INCLUDED
#define GAME_H_INCLUDED

#include <allegro5/allegro.h>
#include "UI.h"

/**
 * @brief Main class that runs the whole game.
 * @details All game procedures must be processed through this class.
 */
class Game
{
public:
	void execute();
public:
	Game(bool testMode = false);
	~Game();
	void game_init();
	bool game_update();
	void game_draw();
private:
	void apply_window_preset(int index);
	/**
	 * @brief States of the game process in game_update.
	 * @see Game::game_update()
	 */
	enum class STATE {
		MENU,  // 進入遊戲後主選單
		SETTINGS, // 音量與互動提示設定頁
		LEVEL_SELECT, //關卡選擇
		START, // -> LEVEL
		LEVEL, // -> PAUSE, END
		PAUSE, // -> LEVEL
		END
	};
	STATE state;
	STATE settings_return_state = STATE::MENU;
	ALLEGRO_EVENT event;
	ALLEGRO_BITMAP *game_icon;
	ALLEGRO_BITMAP *background;
private:
	ALLEGRO_DISPLAY *display;
	ALLEGRO_TIMER *timer;
	ALLEGRO_EVENT_QUEUE *event_queue;
	UI *ui;

	int bestStars[7]{}; // 依關卡編號 1～6 記錄本次遊戲最高星數
	int selected_level = 1;	//紀錄選擇第幾關

	int unlocked_level = 1; // 本次執行期間的解鎖進度
};

#endif
