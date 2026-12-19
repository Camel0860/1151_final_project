#include "ExtinguisherStand.h"
#include "../Player.h"
#include "../items/FireExtinguisher.h"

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
    drawStationSprite("./assets/image/kitchen/station_extinguisher_stand.png");
    drawItemOnStation();
}
