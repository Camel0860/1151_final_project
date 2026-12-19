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

    auto* station=DC->level->get_interactable_station(DC->player->getInteractPoint(),45.0f);
    if(station && station->shape) {
        auto font=FC->caviar_dreams[FontSize::SMALL];
        float x=station->shape->center_x(), y=station->shape->center_y()-35;
        al_draw_filled_rectangle(x-42,y-2,x+42,y+15,al_map_rgb(60,40,30));
        al_draw_text(font,al_map_rgb(255,255,255),x,y,ALLEGRO_ALIGN_CENTRE,"E / Space");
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
    auto small = FC->caviar_dreams[FontSize::SMALL];

    // 顯示關卡剩餘時間
    al_draw_textf(font, time<=30 ? red : black, 700, 8,
        ALLEGRO_ALIGN_CENTRE,
        "Time: %02d:%02d", time / 60, time % 60);

    al_draw_filled_rectangle(615,40,785,47,white);
    al_draw_filled_rectangle(615,40,615+170.f*order.left/order.totalFrames,47,time<=30?red:green);
    // 顯示本關營業額
    al_draw_textf(font, black, 700, 55,
        ALLEGRO_ALIGN_CENTRE,
        "Money: $%d", order.score);
    al_draw_textf(small, order.score>=order.target?green:black,700,82,ALLEGRO_ALIGN_CENTRE,"Target $%d %s",order.target,order.score>=order.target?"(Reached)":"");

    // 顯示目前 Combo
    al_draw_textf(font, black, 700, 95,
        ALLEGRO_ALIGN_CENTRE,
        "Combo: %d", order.combo);

    // 依序繪製三張訂單
    for (int i = 0; i < 3; i++) {

        // 取得第 i 張訂單
        auto& ticket = order.tickets[i];

        // 設定每張訂單的垂直位置
        int y = 140 + i * 132;

        // 繪製訂單白色背景
        al_draw_filled_rounded_rectangle(
            610, y, 790, y + 120,
            10, 10, white
        );

        // 顯示料理名稱
        al_draw_text(font, black, 700, y + 10,
            ALLEGRO_ALIGN_CENTRE, ticket.name);

        // 顯示食材及售價（每行最多兩份）
        const char* names[]={"Lettuce","Tomato","Meat","Bread","Cheese"};
        for (size_t j=0;j<ticket.recipe.size();++j) {
            const auto& ing=ticket.recipe[j];
            al_draw_textf(small,black, j%2?745:655,y+36+14*(j/2),ALLEGRO_ALIGN_CENTRE,"%s %s",names[static_cast<int>(ing.type)],ing.required==FoodState::CHOPPED?"cut":ing.required==FoodState::DONE?"cook":"raw");
        }
        // 計算訂單剩餘秒數
        int seconds = order.seconds(ticket.left);

        // 剩餘時間小於等於十秒時變紅色
        ALLEGRO_COLOR color = (seconds <= 10) ? red : green;

        // 顯示訂單剩餘秒數
        al_draw_textf(font, color, 700, y + 65,
            ALLEGRO_ALIGN_CENTRE,
            "%d s / $%d", seconds,ticket.price);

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
    if (order.expiredNotice > 0) al_draw_textf(small,red,700,538,ALLEGRO_ALIGN_CENTRE,"Expired -$%d",order.lateFee);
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

void UI::draw_result() {
    auto& o=DataCenter::get_instance()->orderSystem;
    auto& fonts=FontCenter::get_instance()->caviar_dreams;
    auto ink=al_map_rgb(70,44,34), green=al_map_rgb(36,114,86), red=al_map_rgb(184,57,40);
    auto f=fonts[FontSize::MEDIUM], title=fonts[FontSize::LARGE];
    int c=ALLEGRO_ALIGN_CENTRE;
    al_clear_to_color(al_map_rgb(255,235,200));
    al_draw_textf(title,o.passed()?green:red,400,45,c,"Level %d - %s",o.level,o.passed()?"PASSED":"FAILED");
    al_draw_textf(title,ink,400,105,c,"$%d / $%d",o.score,o.target);
    al_draw_textf(f,ink,400,165,c,"Stars: %d / 3",o.stars());
    al_draw_textf(f,ink,400,210,c,"Sales $%d   Tips $%d   Fines $%d",o.sales,o.tips,o.fines);
    al_draw_textf(f,ink,400,260,c,"Served %d   Expired %d   Wrong %d",o.completed,o.missed,o.wrong);
    al_draw_textf(f,ink,400,305,c,"Best combo: %d",o.best);
    al_draw_textf(f,ink,400,350,c,"Star targets: %d / %d / %d",o.target,o.target+150,o.target+350);
    if(o.passed() && o.level<2) al_draw_text(f,green,400,410,c,"N: Next level");
    al_draw_text(f,ink,400,460,c,"R: Retry   Enter: Levels");
    al_draw_text(f,ink,400,505,c,"Esc: Main menu");
}
