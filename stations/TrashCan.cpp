#include "TrashCan.h"
#include "../Player.h"
#include <allegro5/allegro_primitives.h>

TrashCan::TrashCan(float x, float y, float w, float h)
    : WorkStation(x, y, w, h)
{
}

void TrashCan::interact(Player& chef)
{
    // 如果廚師手上有拿東西，直接拿走並讓 unique_ptr 離開函式自動釋放（丟棄）
    if (chef.hasItem()) {
        auto discarded = chef.takeItem();
    }
}

void TrashCan::draw()
{
    WorkStation::draw();
    if (!shape) return;

    float cx = shape->center_x();
    float cy = shape->center_y();

    // 深鐵灰色圓形垃圾桶蓋（暫代貼圖）
    al_draw_filled_circle(cx, cy, 16.0f, al_map_rgb(65, 70, 75));
    al_draw_circle(cx, cy, 16.0f, al_map_rgb(30, 30, 35), 2.5f);
    al_draw_line(cx - 8, cy - 8, cx + 8, cy + 8, al_map_rgb(200, 70, 70), 2.0f);
    al_draw_line(cx + 8, cy - 8, cx - 8, cy + 8, al_map_rgb(200, 70, 70), 2.0f);
}