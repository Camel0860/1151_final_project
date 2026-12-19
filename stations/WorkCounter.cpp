#include "WorkCounter.h"
#include "../Player.h"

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
    drawStationSprite("./assets/image/kitchen/station_counter.png");
    drawItemOnStation();
}
