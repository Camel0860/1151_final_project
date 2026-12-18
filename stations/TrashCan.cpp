#include "TrashCan.h"
#include "../Player.h"
#include <allegro5/allegro_primitives.h>

TrashCan::TrashCan(float x, float y, float w, float h)
    : WorkStation(x, y, w, h)
{
}

void TrashCan::interact(Player& chef)
{
    if (!chef.hasItem()) return;

    // 1. 拿著盤子：只清空盤內食材，保留盤子本身
    if (Plate* plate = chef.getHeldPlate()) {
        plate->clear();
        return;
    }

    // 2. 拿著食材：直接丟棄（unique_ptr 離開作用域自動釋放）
    if (chef.isHolding(ItemType::FOOD)) {
        auto discarded = chef.takeItem();
        return;
    }

    // 3. 拿著滅火器：不允許丟進垃圾桶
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
