#include "UI.h"
#include "Utils.h"
#include "data/DataCenter.h"
#include "data/ImageCenter.h"
#include "data/FontCenter.h"
#include "data/SoundCenter.h"
#include <algorithm>
#include <cmath>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_font.h>
#include "shapes/Point.h"
#include "shapes/Rectangle.h"
#include "Player.h"
#include "OrderSystem.h"

#include "Level.h"

void
UI::menu(){	//起始主選單	

}

void
UI::init() {	//初始化
	love = nullptr;
}

void
UI::update() {	//更新狀態
	
}

void
UI::draw() {	//繪製畫面
	// 舊塔防愛心血量已移除，廚房模式 UI 統一由 draw_orders() 與 draw_result() 繪製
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
        int y = 128 + i * 138;

        // 繪製訂單白色背景
        al_draw_filled_rounded_rectangle(
            610, y, 790, y + 130,
            10, 10, white
        );

        // 顯示料理名稱
        al_draw_text(font, black, 700, y + 4,
                     ALLEGRO_ALIGN_CENTRE, ticket.name);

        // 顯示餐點圖示
        if (ticket.icon)
        {
            ALLEGRO_BITMAP *icon =
                ImageCenter::get_instance()->get(ticket.icon);

            if (icon)
            {
                al_draw_scaled_bitmap(
                    icon,
                    0, 0,
                    al_get_bitmap_width(icon),
                    al_get_bitmap_height(icon),
                    618, y + 32,
                    76, 76,
                    0);
            }
        }

        // 計算訂單剩餘秒數
        int seconds = order.seconds(ticket.left);

        // 剩餘時間小於等於十秒時變紅色
        ALLEGRO_COLOR color = (seconds <= 10) ? red : green;

        // 顯示訂單剩餘秒數
        al_draw_textf(font, color, 740, y + 40,
            ALLEGRO_ALIGN_CENTRE,
            "%d s", seconds);
        al_draw_textf(font, black, 740, y + 72,
            ALLEGRO_ALIGN_CENTRE, "$%d", ticket.price);

        // 計算剩餘時間比例
        float ratio = (float)ticket.left / order.duration;

        // 繪製進度條底色
        al_draw_filled_rectangle(
            625, y + 112, 775, y + 122,
            al_map_rgb(220, 220, 220)
        );

        // 繪製剩餘時間進度條
        al_draw_filled_rectangle(
            625, y + 112,
            625 + 150 * ratio, y + 122,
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

    // 右側欄底部顯示即時音量／靜音狀態（按 M 可隨時快速靜音）
    SoundCenter *SC = SoundCenter::get_instance();
    if (SC->is_muted()) {
        al_draw_text(small, red, 700, 582, ALLEGRO_ALIGN_CENTRE, "Audio: MUTED (M)");
    } else {
        int volPct = static_cast<int>(std::round(SC->get_master_volume() * 100.0f));
        al_draw_textf(small, black, 700, 582, ALLEGRO_ALIGN_CENTRE, "Vol: %d%%  (M: Mute)", volPct);
    }

}

void UI::draw_settings() {
    DataCenter *DC = DataCenter::get_instance();
    SoundCenter *SC = SoundCenter::get_instance();
    auto& fonts = FontCenter::get_instance()->caviar_dreams;
    ALLEGRO_FONT *title = fonts[FontSize::LARGE];
    ALLEGRO_FONT *med   = fonts[FontSize::MEDIUM];
    ALLEGRO_FONT *small = fonts[FontSize::SMALL];

    ALLEGRO_COLOR ink   = al_map_rgb(70, 44, 34);
    ALLEGRO_COLOR green = al_map_rgb(36, 134, 86);
    ALLEGRO_COLOR red   = al_map_rgb(184, 57, 40);
    ALLEGRO_COLOR card  = al_map_rgb(255, 250, 240);
    int c = ALLEGRO_ALIGN_CENTRE;

    al_clear_to_color(al_map_rgb(255, 235, 200));
    al_draw_text(title, ink, 400, 28, c, "SETTINGS");

    // 卡片 1：主音量與靜音設定
    al_draw_filled_rounded_rectangle(130, 82, 670, 222, 12, 12, card);
    al_draw_rounded_rectangle(130, 82, 670, 222, 12, 12, al_map_rgb(200, 170, 130), 2.0f);

    int volPct = static_cast<int>(std::round(SC->get_master_volume() * 100.0f));
    if (SC->is_muted()) {
        al_draw_textf(med, red, 400, 96, c, "Master Volume: %d%% (MUTED)", volPct);
    } else {
        al_draw_textf(med, ink, 400, 96, c, "Master Volume: %d%%", volPct);
    }

    float barX = 220.0f, barY = 136.0f, barW = 360.0f, barH = 20.0f;
    al_draw_filled_rounded_rectangle(barX, barY, barX + barW, barY + barH, 6, 6, al_map_rgb(220, 215, 205));
    float fillRatio = SC->is_muted() ? 0.0f : SC->get_master_volume();
    if (fillRatio > 0.0f) {
        al_draw_filled_rounded_rectangle(
            barX, barY, barX + barW * fillRatio, barY + barH,
            6, 6, green
        );
    }
    al_draw_rounded_rectangle(barX, barY, barX + barW, barY + barH, 6, 6, ink, 1.5f);

    al_draw_text(small, ink, 400, 170, c, "Left / Right (or A / D): Adjust Volume (-/+ 10%)");
    al_draw_text(small, SC->is_muted() ? red : ink, 400, 192, c, "M: Toggle Mute");

    // 卡片 2：視窗大小與互動提示開關
    al_draw_filled_rounded_rectangle(130, 236, 670, 412, 12, 12, card);
    al_draw_rounded_rectangle(130, 236, 670, 412, 12, 12, al_map_rgb(200, 170, 130), 2.0f);

    static constexpr const char* sizeLabels[3] = {"800 x 600", "1000 x 750", "1200 x 900"};
    int sizeIdx = (DC->window_scale_index >= 0 && DC->window_scale_index < 3) ? DC->window_scale_index : 0;
    al_draw_textf(med, ink, 400, 250, c, "Window Size: %s", sizeLabels[sizeIdx]);
    al_draw_text(small, ink, 400, 286, c, "W: Cycle Window Size (or drag window border freely)");

    al_draw_line(180, 314, 620, 314, al_map_rgb(220, 195, 160), 1.5f);

    al_draw_textf(
        med,
        DC->show_interact_hint ? green : red,
        400, 330, c,
        "Interact Key Hint [E]: %s",
        DC->show_interact_hint ? "ON" : "OFF"
    );
    al_draw_text(small, ink, 400, 370, c, "H / Space / Enter: Toggle [E] Prompt Above Nearby Station");

    // 卡片 3：操作說明速查
    al_draw_filled_rounded_rectangle(130, 426, 670, 516, 12, 12, card);
    al_draw_rounded_rectangle(130, 426, 670, 516, 12, 12, al_map_rgb(200, 170, 130), 2.0f);
    al_draw_text(small, ink, 400, 439, c, "Controls: WASD Move  |  Left Shift Dash  |  E / Space Interact");
    al_draw_text(small, ink, 400, 463, c, "Hold E / Space: Chop / Wash Plate / Spray Extinguisher");
    al_draw_text(small, ink, 400, 487, c, "P: Pause  |  M: Quick Mute");

    al_draw_text(med, ink, 400, 536, c, "Esc / S: Back");
}

void UI::draw_stars(int count, int cx, int cy, int size, int spacing) {
    auto images = ImageCenter::get_instance();
    for (int i = 0; i < 3; ++i) {
        auto star = images->get(i < count ? "./assets/image/ui/star_gold.png"
                                          : "./assets/image/ui/star_gray.png");
        al_draw_scaled_bitmap(star, 0, 0, al_get_bitmap_width(star), al_get_bitmap_height(star),
            cx + (i-1)*spacing - size/2, cy - size/2, size, size, 0);
    }
}

void UI::draw_result() {
    const auto& o = DataCenter::get_instance()->orderSystem;
    auto& fonts = FontCenter::get_instance()->caviar_dreams;
    auto f = fonts[FontSize::MEDIUM], title = fonts[FontSize::LARGE];
    const auto ink = al_map_rgb(76, 47, 32), paper = al_map_rgb(255, 250, 236);
    const auto green = al_map_rgb(36, 112, 80), red = al_map_rgb(172, 58, 42);
    const auto rule = al_map_rgb(201, 172, 132);
    const int c = ALLEGRO_ALIGN_CENTRE;
    auto image = [](const char* path, int x, int y, int w, int h) {
        auto bmp = ImageCenter::get_instance()->get(path);
        al_draw_scaled_bitmap(bmp, 0, 0, al_get_bitmap_width(bmp), al_get_bitmap_height(bmp),
                              x, y, w, h, 0);
    };
    image("./assets/image/ui/wood.png", 0, 0, 800, 600);
    al_draw_filled_rounded_rectangle(66, 41, 742, 520, 12, 12, al_map_rgba(42, 20, 6, 100));
    al_draw_filled_rounded_rectangle(62, 34, 738, 512, 12, 12, paper);
    al_draw_rounded_rectangle(73, 45, 727, 501, 8, 8, rule, 2);
    image("./assets/image/ui/pin.png", 377, 12, 46, 46);
    al_draw_textf(f, o.passed() ? green : red, 400, 68, c,
                  "LEVEL %d   /   %s", o.level, o.passed() ? "PASSED" : "FAILED");
    draw_stars(o.stars(), 400, 157, 94, 126);
    for (int y : {218, 294, 421})
        for (int x = 106; x < 690; x += 14)
            al_draw_line(x, y, x+7, y, rule, 2);

    al_draw_textf(title, ink, 400, 233, c, "Total    %s$%d", o.score < 0 ? "-" : "", std::abs(o.score));
    al_draw_textf(f, ink, 254, 314, c, "Complete   %d", o.completed);
    al_draw_textf(f, ink, 546, 314, c, "Missed   %d", o.missed);
    al_draw_textf(f, ink, 192, 370, c, "Sales  $%d", o.sales);
    al_draw_textf(f, green, 400, 370, c, "Tips  $%d", o.tips);
    al_draw_textf(f, red, 608, 370, c, "Penalty  %s$%d", o.fines ? "-" : "", o.fines);
    int next = o.nextStarTarget();
    if (next)
        al_draw_textf(f, ink, 400, 446, c, "Next star   $%d   ($%d to go)", next, next-o.score);
    else
        al_draw_text(f, green, 400, 446, c, "All stars earned!");
    al_draw_filled_rounded_rectangle(48, 532, 752, 587, 12, 12, ink);
    al_draw_text(f, paper, 400, 545, c, o.passed() && o.level == 1
        ? "R  Retry      Enter  Levels      N  Next      Esc  Menu"
        : "R  Retry          Enter  Levels          Esc  Menu");
}
