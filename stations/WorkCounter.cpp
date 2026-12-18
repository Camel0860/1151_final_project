#include "WorkCounter.h"
#include "../Player.h"
#include <allegro5/allegro_primitives.h>

WorkCounter::WorkCounter(float x, float y, float w, float h, std::unique_ptr<Item> initialItem)
    : WorkStation(x, y, w, h)
{
    itemOnStation = std::move(initialItem);
}

void WorkCounter::interact(Player& chef)
{
    // 1. 優先嘗試裝盤組合（手持盤裝桌上熟食，或手持熟食放進桌上乾淨盤）
    if (tryPlateTransfer(chef)) {
        return;
    }

    // 2. 桌面為空且廚師手上有道具 -> 放到桌上
    if (!itemOnStation && chef.hasItem()) {
        itemOnStation = chef.takeItem();
        return;
    }

    // 3. 桌上有道具且廚師空手 -> 拿回手上
    if (itemOnStation && !chef.hasItem()) {
        chef.giveItem(std::move(itemOnStation));
    }
}

void WorkCounter::draw()
{
    WorkStation::draw();
    if (!shape) return;

    float cx = shape->center_x();
    float cy = shape->center_y();

    // 淺木色平滑檯面，區別於其他特殊設備
    al_draw_filled_rectangle(cx - 17, cy - 17, cx + 17, cy + 17, al_map_rgb(195, 165, 130));
    al_draw_rectangle(cx - 17, cy - 17, cx + 17, cy + 17, al_map_rgb(140, 110, 80), 1.5f);

    drawItemOnStation();
}
