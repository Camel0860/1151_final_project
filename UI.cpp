#include "UI.h"
#include "Utils.h"
#include "data/DataCenter.h"
#include "data/ImageCenter.h"
#include "data/FontCenter.h"
#include <algorithm>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_font.h>
#include "shapes/Point.h"
#include "shapes/Rectangle.h"
#include "Player.h"
#include "OrderSystem.h"

#include "Level.h"

// fixed settings
constexpr char love_img_path[] = "./assets/image/love.png";
constexpr int love_img_padding = 5;


void
UI::menu(){	//起始主選單	

}

void
UI::init() {	//初始化
	DataCenter *DC = DataCenter::get_instance();
	ImageCenter *IC = ImageCenter::get_instance();
	love = IC->get(love_img_path);
	
}

void
UI::update() {	//更新狀態
	
}

void
UI::draw() {	//繪製畫面
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	const Point &mouse = DC->mouse;
	// draw HP
	const int &game_field_length = DC->game_field_length;
	const int &player_HP = DC->player->HP;
	int love_width = al_get_bitmap_width(love);
	for(int i = 1; i <= player_HP; ++i) {
		al_draw_bitmap(love, game_field_length - (love_width + love_img_padding) * i, love_img_padding, 0);
	}

}

void UI::draw_orders()
{
    // 取得遊戲資料及字型
    DataCenter *DC = DataCenter::get_instance();
    FontCenter *FC = FontCenter::get_instance();

    // 取得訂單系統的參照
    auto& order = DC->orderSystem;

    // 避免訂單尚未初始化
    if (order.duration <= 0) return;

    // 設定字型
    ALLEGRO_FONT *font = FC->caviar_dreams[FontSize::MEDIUM];

    // 設定顏色
    ALLEGRO_COLOR black = al_map_rgb(60, 40, 30);
    ALLEGRO_COLOR white = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR green = al_map_rgb(80, 180, 90);
    ALLEGRO_COLOR red = al_map_rgb(220, 70, 70);

    // 繪製右側背景
    al_draw_filled_rectangle(
        600, 0, 800, 600,
        al_map_rgb(255, 235, 200)
    );

    // 將剩餘幀數轉換成秒數
    int time = order.seconds(order.left);

    // 顯示關卡剩餘時間
    al_draw_textf(font, black, 700, 15,
        ALLEGRO_ALIGN_CENTRE,
        "Time: %02d:%02d", time / 60, time % 60);

    // 顯示本關營業額
    al_draw_textf(font, black, 700, 55,
        ALLEGRO_ALIGN_CENTRE,
        "Money: $%d", order.score);

    // 顯示目前 Combo
    al_draw_textf(font, black, 700, 95,
        ALLEGRO_ALIGN_CENTRE,
        "Combo: %d", order.combo);

    // 依序繪製三張訂單
    for (int i = 0; i < 3; i++) {

        // 取得第 i 張訂單
        auto& ticket = order.tickets[i];

        // 設定每張訂單的垂直位置
        int y = 145 + i * 140;

        // 繪製訂單白色背景
        al_draw_filled_rounded_rectangle(
            610, y, 790, y + 120,
            10, 10, white
        );

        // 顯示料理名稱
        al_draw_text(font, black, 700, y + 10,
            ALLEGRO_ALIGN_CENTRE, ticket.name);

        // 計算訂單剩餘秒數
        int seconds = order.seconds(ticket.left);

        // 剩餘時間小於等於十秒時變紅色
        ALLEGRO_COLOR color = (seconds <= 10) ? red : green;

        // 顯示訂單剩餘秒數
        al_draw_textf(font, color, 700, y + 45,
            ALLEGRO_ALIGN_CENTRE,
            "%d s", seconds);

        // 計算剩餘時間比例
        float ratio = (float)ticket.left / order.duration;

        // 繪製進度條底色
        al_draw_filled_rectangle(
            625, y + 90, 775, y + 105,
            al_map_rgb(220, 220, 220)
        );

        // 繪製剩餘時間進度條
        al_draw_filled_rectangle(
            625, y + 90,
            625 + 150 * ratio, y + 105,
            color
        );
    }
    // 出餐結果提示（約一秒）
    if (order.notice > 0) {
        if (order.bonus > 0) {
            al_draw_textf(font, green, 700, 555,
                ALLEGRO_ALIGN_CENTRE, "+$%d", order.bonus);
        } else {
            al_draw_text(font, red, 700, 555,
                ALLEGRO_ALIGN_CENTRE, "Wrong dish");
        }
    }

}
