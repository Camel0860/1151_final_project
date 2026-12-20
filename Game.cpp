#include "Game.h"
#include "Utils.h"
#include "data/DataCenter.h"
#include "data/OperationCenter.h"
#include "data/SoundCenter.h"
#include "data/ImageCenter.h"
#include "data/FontCenter.h"
#include "Player.h"
#include "Level.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_acodec.h>
#include <vector>
#include <cstring>

#include <string>

namespace {
bool canStartLevel(int level, int unlocked) {
    return level >= 1 && level <= 2 && level <= unlocked;
}

void drawLevelBoard(int selected, int unlocked, const int (&bestStars)[7]) {
    auto IC = ImageCenter::get_instance();
    auto body = FontCenter::get_instance()->caviar_dreams[FontSize::MEDIUM];
    auto ink = al_map_rgb(71, 43, 30), cream = al_map_rgb(255, 245, 220);
    auto gold = al_map_rgb(255, 215, 62), gray = al_map_rgb(72, 67, 64);
    const int center = ALLEGRO_ALIGN_CENTRE;
    auto draw = [&](const std::string& name, int x, int y, int w, int h) {
        auto bmp = IC->get("./assets/image/ui/" + name + ".png");
        al_draw_scaled_bitmap(bmp, 0, 0, al_get_bitmap_width(bmp), al_get_bitmap_height(bmp),
                              x, y, w, h, 0);
    };

    draw("wood", 0, 0, 800, 600);
    draw("title", 190, 6, 420, 70);
    for (int n = 1; n <= 6; ++n) {
        const int cx = 178 + (n-1)%3 * 222;
        const int y = 78 + (n-1)/3 * 228;
        const bool open = canStartLevel(n, unlocked);
        // 黃框和訂單紙共用相同畫布，圖釘已包含在紙張內。
        if (n == selected) draw("focus", cx-96, y, 192, 224);
        if (open) {
            draw("level_" + std::to_string(n), cx-96, y, 192, 224);
            if (bestStars[n] > 0)
                UI::draw_stars(bestStars[n], cx, y+174, 30, 36);
        } else {
            draw("blank_locked", cx-96, y, 192, 224);
            al_draw_textf(body, gray, cx, y+83, center, "Level %d", n);
            al_draw_circle(cx, y+128, 8, gray, 3);
            al_draw_filled_rounded_rectangle(cx-13, y+128, cx+13, y+146, 3, 3, gray);
        }
    }
    al_draw_filled_rounded_rectangle(180, 540, 620, 590, 12, 12, ink);
    al_draw_text(body, gold, 300, 550, center,
        canStartLevel(selected, unlocked) ? "Enter   Play" : "Locked");
    al_draw_text(body, cream, 500, 550, center, "Esc   Back");
}
}

// fixed settings
constexpr char game_icon_img_path[] = "./assets/image/game_icon.png";
constexpr char game_start_sound_path[] = "./assets/sound/enter.mp3";
constexpr char menu_bg_path[] = "./assets/image/ui/menu_backg.png";

constexpr char bgm_menu_path[] = "./assets/sound/opening.wav";
constexpr char bgm_normal_path[] = "./assets/sound/bgm_normal.mp3";
constexpr char bgm_hurry_path[] = "./assets/sound/bgm_hurry.mp3";
constexpr int bgm_hurry_threshold_sec = 30;

/**
 * @brief Game entry.
 * @details The function processes all allegro events and update the event state to a generic data storage (i.e. DataCenter).
 * For timer event, the game_update and game_draw function will be called if and only if the current is timer.
 */
void
Game::execute() {
	DataCenter *DC = DataCenter::get_instance();
	// main game loop
	bool run = true;
	while(run) {
		// process all events here
		al_wait_for_event(event_queue, &event);
		switch(event.type) {
			case ALLEGRO_EVENT_TIMER: {
				run &= game_update();
				game_draw();
				break;
			} case ALLEGRO_EVENT_DISPLAY_CLOSE: { // stop game
				run = false;
				break;
			} case ALLEGRO_EVENT_DISPLAY_RESIZE: {
				al_acknowledge_resize(display);
				break;
			} case ALLEGRO_EVENT_KEY_DOWN: {
				DC->key_state[event.keyboard.keycode] = true;
				break;
			} case ALLEGRO_EVENT_KEY_UP: {
				DC->key_state[event.keyboard.keycode] = false;
				break;
			} case ALLEGRO_EVENT_MOUSE_AXES: {
				DC->mouse.x = event.mouse.x;
				DC->mouse.y = event.mouse.y;
				break;
			} case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN: {
				DC->mouse_state[event.mouse.button] = true;
				break;
			} case ALLEGRO_EVENT_MOUSE_BUTTON_UP: {
				DC->mouse_state[event.mouse.button] = false;
				break;
			} default: break;
		}
	}
}

/**
 * @brief Initialize all allegro addons and the game body.
 * @details Only one timer is created since a game and all its data should be processed synchronously.
 */
Game::Game(bool testMode) {
	DataCenter *DC = DataCenter::get_instance();
	GAME_ASSERT(al_init(), "failed to initialize allegro.");

	// initialize allegro addons
	bool addon_init = true;
	addon_init &= al_init_primitives_addon();
	addon_init &= al_init_font_addon();
	addon_init &= al_init_ttf_addon();
	addon_init &= al_init_image_addon();
	addon_init &= al_init_acodec_addon();
	GAME_ASSERT(addon_init, "failed to initialize allegro addons.");

	if(testMode) {
		timer = nullptr;
		event_queue = nullptr;
		display = nullptr;
		debug_log("Game initialized in test mode.\n");
		return;
	}

	// initialize events
	bool event_init = true;
	event_init &= al_install_keyboard();
	event_init &= al_install_mouse();
	event_init &= al_install_audio();
	GAME_ASSERT(event_init, "failed to initialize allegro events.");

	// initialize game body
	GAME_ASSERT(
		timer = al_create_timer(1.0 / DC->FPS),
		"failed to create timer.");
	GAME_ASSERT(
		event_queue = al_create_event_queue(),
		"failed to create event queue.");
	al_set_new_display_flags(ALLEGRO_WINDOWED | ALLEGRO_RESIZABLE);
	GAME_ASSERT(
		display = al_create_display(DC->window_width, DC->window_height),
		"failed to create display.");

	debug_log("Game initialized.\n");
	game_init();
}

/**
 * @brief Initialize all auxiliary resources.
 */
void
Game::game_init() {
	DataCenter *DC = DataCenter::get_instance();
	SoundCenter *SC = SoundCenter::get_instance();
	ImageCenter *IC = ImageCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	// set window icon
	game_icon = IC->get(game_icon_img_path);
	al_set_display_icon(display, game_icon);

	// register events to event_queue
    al_register_event_source(event_queue, al_get_display_event_source(display));
    al_register_event_source(event_queue, al_get_keyboard_event_source());
    al_register_event_source(event_queue, al_get_mouse_event_source());
    al_register_event_source(event_queue, al_get_timer_event_source(timer));

	// init sound setting
	SC->init();

	// init font setting
	FC->init();

	ui = new UI();
	ui->init();

	DC->level->init();

	// game start（廚房背景改由 Level::draw() 繪製 ground.png，不再載入舊 StartBackground.jpg）
	background = nullptr;
	debug_log("Game state: change to MENU\n");
	state = STATE::MENU;
	al_start_timer(timer);
}

/**
 * @brief The function processes all data update.
 * @details The behavior of the whole game body is determined by its state.
 * @return Whether the game should keep running (true) or reaches the termination criteria (false).
 * @see Game::STATE
 */
bool
Game::game_update() {
	DataCenter *DC = DataCenter::get_instance();
	OperationCenter *OC = OperationCenter::get_instance();
	SoundCenter *SC = SoundCenter::get_instance();
	static ALLEGRO_SAMPLE_INSTANCE *background = nullptr;
	static bool is_hurry_bgm = false;

	auto stop_bgm = [&]() {
		if (background) {
			al_stop_sample_instance(background);
			al_set_sample_instance_position(background, 0);
			al_set_sample_instance_playmode(background, ALLEGRO_PLAYMODE_ONCE);
			background = nullptr;
		}
		is_hurry_bgm = false;
	};

	// 全域快速靜音快捷鍵（任意畫面按下 M 即可切換靜音）
	if (DC->key_state[ALLEGRO_KEY_M] && !DC->prev_key_state[ALLEGRO_KEY_M]) {
		SC->toggle_mute();
	}

	if (state == STATE::MENU || state == STATE::LEVEL_SELECT || state == STATE::START)
	{
		if (!background)
		{
			background = SC->play(bgm_menu_path, ALLEGRO_PLAYMODE_LOOP);
		}
	}

	// 所有進入教學的路徑只初始化一次，讓背景和實際開局完全相同。
    auto openGuide = [&]() {
        DC->level->load_level(selected_level);
        DC->orderSystem.start(selected_level, static_cast<int>(DC->FPS));
        delete DC->player;
        DC->player = new Player();
        state = STATE::START;
    };

    switch(state) {
		case STATE::MENU: {
        if(DC->key_state[ALLEGRO_KEY_ESCAPE] && !DC->prev_key_state[ALLEGRO_KEY_ESCAPE]) return false;
        if(DC->key_state[ALLEGRO_KEY_S] && !DC->prev_key_state[ALLEGRO_KEY_S]) {
            settings_return_state = STATE::MENU;
            state = STATE::SETTINGS;
            break;
        }
        if(DC->key_state[ALLEGRO_KEY_ENTER] &&
           !DC->prev_key_state[ALLEGRO_KEY_ENTER]) {
            SC->play(game_start_sound_path, ALLEGRO_PLAYMODE_ONCE);
            state = STATE::LEVEL_SELECT;
        }
        break;
    } case STATE::SETTINGS: {
        // 左右鍵 / A D / - + 調整主音量（每次 ±10%）
        bool volDown = (DC->key_state[ALLEGRO_KEY_LEFT] && !DC->prev_key_state[ALLEGRO_KEY_LEFT]) ||
                       (DC->key_state[ALLEGRO_KEY_A] && !DC->prev_key_state[ALLEGRO_KEY_A]) ||
                       (DC->key_state[ALLEGRO_KEY_MINUS] && !DC->prev_key_state[ALLEGRO_KEY_MINUS]);
        bool volUp = (DC->key_state[ALLEGRO_KEY_RIGHT] && !DC->prev_key_state[ALLEGRO_KEY_RIGHT]) ||
                     (DC->key_state[ALLEGRO_KEY_D] && !DC->prev_key_state[ALLEGRO_KEY_D]) ||
                     (DC->key_state[ALLEGRO_KEY_EQUALS] && !DC->prev_key_state[ALLEGRO_KEY_EQUALS]);
        if (volDown) SC->adjust_master_volume(-0.1f);
        if (volUp)   SC->adjust_master_volume(0.1f);

        // H / E / Space / Enter 切換靠近工作台時是否顯示 [E] 提示字樣
        bool toggleHint = (DC->key_state[ALLEGRO_KEY_H] && !DC->prev_key_state[ALLEGRO_KEY_H]) ||
                          (DC->key_state[ALLEGRO_KEY_E] && !DC->prev_key_state[ALLEGRO_KEY_E]) ||
                          (DC->key_state[ALLEGRO_KEY_SPACE] && !DC->prev_key_state[ALLEGRO_KEY_SPACE]) ||
                          (DC->key_state[ALLEGRO_KEY_ENTER] && !DC->prev_key_state[ALLEGRO_KEY_ENTER]);
        if (toggleHint) {
            DC->show_interact_hint = !DC->show_interact_hint;
        }

        // W 切換視窗大小預設（800x600 / 1000x750 / 1200x900）
        if (DC->key_state[ALLEGRO_KEY_W] && !DC->prev_key_state[ALLEGRO_KEY_W]) {
            DC->window_scale_index = (DC->window_scale_index + 1) % 3;
            apply_window_preset(DC->window_scale_index);
        }

        // Esc / S 返回上一頁（主選單或暫停畫面）
        if ((DC->key_state[ALLEGRO_KEY_ESCAPE] && !DC->prev_key_state[ALLEGRO_KEY_ESCAPE]) ||
            (DC->key_state[ALLEGRO_KEY_S] && !DC->prev_key_state[ALLEGRO_KEY_S])) {
            state = settings_return_state;
        }
        break;
    }
    case STATE::LEVEL_SELECT: {
        auto pressed = [&](int key) {
            return DC->key_state[key] && !DC->prev_key_state[key];
        };
        if (pressed(ALLEGRO_KEY_ESCAPE)) {
            state = STATE::MENU;
            break;
        }
        int index = selected_level - 1;
        if ((pressed(ALLEGRO_KEY_A) || pressed(ALLEGRO_KEY_LEFT)) && index % 3 > 0) --index;
        else if ((pressed(ALLEGRO_KEY_D) || pressed(ALLEGRO_KEY_RIGHT)) && index % 3 < 2) ++index;
        else if ((pressed(ALLEGRO_KEY_W) || pressed(ALLEGRO_KEY_UP)) && index >= 3) index -= 3;
        else if ((pressed(ALLEGRO_KEY_S) || pressed(ALLEGRO_KEY_DOWN)) && index < 3) index += 3;
        selected_level = index + 1;
        if (pressed(ALLEGRO_KEY_ENTER) && canStartLevel(selected_level, unlocked_level)) {
            SC->play(game_start_sound_path, ALLEGRO_PLAYMODE_ONCE);
            openGuide();
        }
        break;
    }
    case STATE::START:
		{
			// 教學期間只繪製關卡，不更新遊戲或倒數，必須放開選關時的 Enter 再按一次。
            if (DC->key_state[ALLEGRO_KEY_ESCAPE] && !DC->prev_key_state[ALLEGRO_KEY_ESCAPE]) {
                state = STATE::LEVEL_SELECT;
                break;
            }
            if (!DC->key_state[ALLEGRO_KEY_ENTER] || DC->prev_key_state[ALLEGRO_KEY_ENTER])
                break;
			SC->play(game_start_sound_path, ALLEGRO_PLAYMODE_ONCE);
			stop_bgm();
			debug_log("<Game> state: change to LEVEL\n");
			state = STATE::LEVEL;
			break;
		}
		case STATE::LEVEL:
		{
			// 依剩餘時間播放一般 BGM，或於最後 30 秒自動切換緊張 BGM
			int remain_sec = DC->orderSystem.seconds(DC->orderSystem.left);
			bool should_hurry = (DC->orderSystem.left > 0 && remain_sec <= bgm_hurry_threshold_sec);
			if (!background)
			{
				background = SC->play(should_hurry ? bgm_hurry_path : bgm_normal_path, ALLEGRO_PLAYMODE_LOOP);
				is_hurry_bgm = should_hurry;
			}
			else if (should_hurry && !is_hurry_bgm)
			{
				stop_bgm();
				background = SC->play(bgm_hurry_path, ALLEGRO_PLAYMODE_LOOP);
				is_hurry_bgm = true;
			}

			// 按下 P 暫停遊戲
			if (DC->key_state[ALLEGRO_KEY_P] &&
				!DC->prev_key_state[ALLEGRO_KEY_P])
			{
				if(background) SC->toggle_playing(background);
				debug_log("<Game> state: change to PAUSE\n");
				state = STATE::PAUSE;
				break;
			}

			break;
		}
        case STATE::PAUSE: {
            if (DC->key_state[ALLEGRO_KEY_S] && !DC->prev_key_state[ALLEGRO_KEY_S]) {
                settings_return_state = STATE::PAUSE;
                state = STATE::SETTINGS;
            } else if (DC->key_state[ALLEGRO_KEY_R] && !DC->prev_key_state[ALLEGRO_KEY_R]) {
                stop_bgm();
                openGuide();
            } else if (DC->key_state[ALLEGRO_KEY_ESCAPE] && !DC->prev_key_state[ALLEGRO_KEY_ESCAPE]) {
                stop_bgm();
                state=STATE::MENU;
            } else if (DC->key_state[ALLEGRO_KEY_P] && !DC->prev_key_state[ALLEGRO_KEY_P]) {
                if(background) SC->toggle_playing(background);
                state=STATE::LEVEL;
            }
            break;
        }
		case STATE::END:
		{

			if (DC->key_state[ALLEGRO_KEY_ESCAPE] && !DC->prev_key_state[ALLEGRO_KEY_ESCAPE]) { state=STATE::MENU; break; }
            if (DC->key_state[ALLEGRO_KEY_N] && !DC->prev_key_state[ALLEGRO_KEY_N] && DC->orderSystem.passed() && selected_level<2) { ++selected_level; openGuide(); break; }
            // 按 Enter 返回關卡選擇畫面
			if (DC->key_state[ALLEGRO_KEY_ENTER] &&
				!DC->prev_key_state[ALLEGRO_KEY_ENTER])
			{

				state = STATE::LEVEL_SELECT;
			}

			// 按 R 重新挑戰目前關卡
			if (DC->key_state[ALLEGRO_KEY_R] &&
				!DC->prev_key_state[ALLEGRO_KEY_R])
			{

				openGuide();
			}

			break;
		}
	}
	// If the game is not paused, we should progress update.
	if (state != STATE::PAUSE)
	{
		SC->update(); // 更新音效
		ui->update(); // 更新使用者介面

		if (state == STATE::LEVEL)
		{
			DC->player->update();	  // 更新玩家
			DC->level->update();	  // 更新地圖與工作台
			OC->update();			  // 更新遊戲物件
			DC->orderSystem.tick();
            if(DC->orderSystem.left<=0) {
                const int stars = DC->orderSystem.stars();
                if (stars > bestStars[selected_level]) bestStars[selected_level] = stars;
                if (DC->orderSystem.passed() && selected_level == 1) unlocked_level = 2;
                stop_bgm();
                state=STATE::END;
            }
		}
	}
	// game_update is finished. The states of current frame will be previous states of the next frame.
	memcpy(DC->prev_key_state, DC->key_state, sizeof(DC->key_state));
	memcpy(DC->prev_mouse_state, DC->mouse_state, sizeof(DC->mouse_state));
	return true;
}

void
Game::apply_window_preset(int index) {
	if (!display) return;
	static constexpr int widths[3]  = {800, 1000, 1200};
	static constexpr int heights[3] = {600, 750, 900};
	int idx = (index >= 0 && index < 3) ? index : 0;
	al_resize_display(display, widths[idx], heights[idx]);
}

/**
 * @brief Draw the whole game and objects.
 */
void
Game::game_draw() {
	DataCenter *DC = DataCenter::get_instance();
	OperationCenter *OC = OperationCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	ImageCenter *IC = ImageCenter::get_instance();

	// 計算 800x600 邏輯畫布到目前實際視窗的等比例縮放與置中位移（保留 4:3 比例不變形）
	const int dispW = al_get_display_width(display);
	const int dispH = al_get_display_height(display);
	const float scaleX = static_cast<float>(dispW) / DC->window_width;
	const float scaleY = static_cast<float>(dispH) / DC->window_height;
	const float scale  = (scaleX < scaleY) ? scaleX : scaleY;
	const float offsetX = (dispW - DC->window_width * scale) * 0.5f;
	const float offsetY = (dispH - DC->window_height * scale) * 0.5f;

	ALLEGRO_TRANSFORM identity;
	al_identity_transform(&identity);
	al_use_transform(&identity);
	al_set_clipping_rectangle(0, 0, dispW, dispH);
	al_clear_to_color(al_map_rgb(20, 20, 20));

	al_set_clipping_rectangle(
		static_cast<int>(offsetX),
		static_cast<int>(offsetY),
		static_cast<int>(DC->window_width * scale),
		static_cast<int>(DC->window_height * scale)
	);
	ALLEGRO_TRANSFORM view;
	al_identity_transform(&view);
	al_scale_transform(&view, scale, scale);
	al_translate_transform(&view, offsetX, offsetY);
	al_use_transform(&view);

	// Flush the game viewport first.
	al_clear_to_color(al_map_rgb(100, 100, 100));
	if (state == STATE::MENU)
	{

		// 背景
		ALLEGRO_BITMAP *menu_bg = IC->get(menu_bg_path);

		al_draw_scaled_bitmap(
			menu_bg,
			0, 0,
			al_get_bitmap_width(menu_bg),
			al_get_bitmap_height(menu_bg),
			0, 0,
			DC->window_width,
			DC->window_height,
			0);

        al_draw_text(FC->caviar_dreams[FontSize::MEDIUM], al_map_rgb(255,255,255), DC->window_width/2, 550, ALLEGRO_ALIGN_CENTRE, "S: Settings   Esc: Quit");
		al_flip_display();
		return;
	}
	if (state == STATE::SETTINGS)
	{
		ui->draw_settings();
		al_flip_display();
		return;
	}
	if(state != STATE::END) {
		// background
		if(background)
			al_draw_bitmap(background, 0, 0, 0);
		if(DC->game_field_length < DC->window_width)
			al_draw_filled_rectangle(
				DC->game_field_length, 0,
				DC->window_width, DC->window_height,
				al_map_rgb(100, 100, 100));
		if(DC->game_field_length < DC->window_height)
			al_draw_filled_rectangle(
				0, DC->game_field_length,
				DC->window_width, DC->window_height,
				al_map_rgb(100, 100, 100));
		// user interface

		if (state == STATE::LEVEL || state == STATE::PAUSE || state == STATE::START)
		{
			DC->level->draw();	// 繪製地圖
			DC->player->draw(); // 繪製玩家
			ui->draw();			// 繪製原本的 UI
			OC->draw();			// 繪製遊戲物件
			ui->draw_orders();	// 繪製訂單、分數及剩餘時間（新增）
		}
	}
	switch(state) {
		case STATE::MENU:
		case STATE::SETTINGS: {
			break;
		}
		case STATE::START: {
            auto guide = IC->get(selected_level == 1 ?
                "./assets/image/ui/guide_1.png" : "./assets/image/ui/guide_2.png");
            // 教學圖依原始比例置中。800 x 600 視窗下，4:3 圖片約為 580 x 435。
            const float sw = al_get_bitmap_width(guide);
            const float sh = al_get_bitmap_height(guide);
            const float maxW = DC->window_width * 0.82f;
            const float maxH = DC->window_height * 0.725f;
            const float scale = (maxW / sw < maxH / sh) ? maxW / sw : maxH / sh;
            const int w = static_cast<int>(sw * scale + 0.5f);
            const int h = static_cast<int>(sh * scale + 0.5f);
            al_draw_scaled_bitmap(guide, 0, 0, sw, sh,
                (DC->window_width - w) / 2, (DC->window_height - h) / 2, w, h, 0);
            break;
        }
		case STATE::LEVEL_SELECT:
            drawLevelBoard(selected_level, unlocked_level, bestStars);
            break;
        case STATE::LEVEL:
		{
			break;
		}
		case STATE::PAUSE:
		{
			// game layout cover
			al_draw_filled_rectangle(0, 0, DC->window_width, DC->window_height, al_map_rgba(50, 50, 50, 64));
			al_draw_text(
				FC->caviar_dreams[FontSize::LARGE], al_map_rgb(255, 255, 255),
				DC->window_width/2., DC->window_height/2.,
				ALLEGRO_ALIGN_CENTRE, "GAME PAUSED");
            al_draw_text(FC->caviar_dreams[FontSize::MEDIUM], al_map_rgb(255,255,255), DC->window_width/2, 360, ALLEGRO_ALIGN_CENTRE, "P: Resume   S: Settings   R: Retry   Esc: Menu");
			break;
		}
		case STATE::END:
		{
            ui->draw_result();
		}
	}
	al_flip_display();
}

Game::~Game() {
	if(display) al_destroy_display(display);
	if(timer) al_destroy_timer(timer);
	if(event_queue) al_destroy_event_queue(event_queue);
}
