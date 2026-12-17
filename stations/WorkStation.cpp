#include "WorkStation.h"
#include "../shapes/Rectangle.h"
#include <allegro5/allegro_primitives.h>

WorkStation::WorkStation(float x, float y, float w, float h)
    : progress(0.0f)
{
    // 建立工作台的矩形碰撞箱（若 Rectangle 建構子需要寬高而非右下座標，再微調成 (x, y, w, h)）
    shape.reset(new Rectangle(x, y, x + w, y + h));
}

void WorkStation::draw()
{
    if (!shape) return;

    float cx = shape->center_x();
    float cy = shape->center_y();

    // 暫時用灰棕色方塊代表工作台本體（之後可換成 ImageCenter 貼圖）
    al_draw_filled_rectangle(cx - 24, cy - 24, cx + 24, cy + 24, al_map_rgb(130, 100, 75));
    al_draw_rectangle(cx - 24, cy - 24, cx + 24, cy + 24, al_map_rgb(80, 60, 45), 2.0f);

    // 如果工作台上有放食材，就把它畫出來
    if (itemOnStation) {
        itemOnStation->draw();
    }

    // 如果正在加工（進度 > 0），就在工作台上方畫一條進度條
    if (progress > 0.0f) {
        float barW = 44.0f;
        float barH = 6.0f;
        float left = cx - barW / 2.0f;
        float top = cy - 34.0f;

        // 進度條底色（深灰）
        al_draw_filled_rectangle(left, top, left + barW, top + barH, al_map_rgb(50, 50, 50));
        // 進度條填充（綠色，上限鎖在 1.0）
        float ratio = (progress > 1.0f) ? 1.0f : progress;
        al_draw_filled_rectangle(left, top, left + barW * ratio, top + barH, al_map_rgb(80, 220, 100));
        // 進度條外框
        al_draw_rectangle(left, top, left + barW, top + barH, al_map_rgb(20, 20, 20), 1.0f);
    }
}