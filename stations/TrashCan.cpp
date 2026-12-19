#include "TrashCan.h"
#include "../Player.h"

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
    drawStationSprite("./assets/image/kitchen/station_trash.png");
}
