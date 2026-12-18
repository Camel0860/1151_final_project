#include "ExtinguisherStand.h"
#include "../Player.h"
#include "../items/FireExtinguisher.h"
#include <allegro5/allegro_primitives.h>

ExtinguisherStand::ExtinguisherStand(float x, float y, float w, float h)
    : WorkStation(x, y, w, h)
{
    // 開局預設在架上擺放一支滅火器
    itemOnStation = std::make_unique<FireExtinguisher>();
}

void ExtinguisherStand::interact(Player& chef)
{
    // 空手且架上有滅火器 -> 拿起滅火器
    if (!chef.hasItem() && itemOnStation) {
        chef.giveItem(std::move(itemOnStation));
        return;
    }

    // 手持滅火器且架子是空的 -> 放回架上
    if (chef.isHolding(ItemType::EXTINGUISHER) && !itemOnStation) {
        itemOnStation = chef.takeItem();
    }
}

void ExtinguisherStand::draw()
{
    if (!shape) return;

    float cx = shape->center_x();
    float cy = shape->center_y();

    // 紅白消防底座標示滅火器專用架
    al_draw_filled_rectangle(cx - 20, cy - 20, cx + 20, cy + 20, al_map_rgb(90, 45, 45));
    al_draw_rectangle(cx - 20, cy - 20, cx + 20, cy + 20, al_map_rgb(220, 60, 60), 2.5f);
    al_draw_circle(cx, cy, 13.0f, al_map_rgb(230, 190, 190), 1.5f);

    drawItemOnStation();
}
