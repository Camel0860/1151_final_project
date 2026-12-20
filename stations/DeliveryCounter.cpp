#include "DeliveryCounter.h"
#include "../Player.h"
#include "../data/DataCenter.h"
#include "../data/SoundCenter.h"

DeliveryCounter::DeliveryCounter(float x, float y, float w, float h)
    : WorkStation(x, y, w, h)
{
}

void DeliveryCounter::interact(Player& chef)
{
    // 情況 1：玩家手持乾淨且裝有料理的盤子 -> 接收出餐並產生髒盤子回收到出餐口旁
    Plate* heldPlate = chef.getHeldPlate();
    if (heldPlate && !heldPlate->isDirty() && !heldPlate->isEmpty()) {
        std::unique_ptr<Plate> submitted = chef.takeHeldPlate();

        // 用同一份訂單系統判定出餐，成功才加營業額並播放出餐音效。
        auto& order = DataCenter::get_instance()->orderSystem;
        if (order.submit(*submitted)) {
            deliveredCount++;
            SoundCenter::get_instance()->play("./assets/sound/enter.mp3", ALLEGRO_PLAYMODE_ONCE);
        }

        // 清空料理並轉為髒盤子，退回出餐口旁的工作檯（若暫時被佔用則先疊在出餐口側邊）
        submitted->clear();
        submitted->setDirty(true);
        if (returnCounter && !returnCounter->hasItemOnStation()) {
            returnCounter->placeItem(std::move(submitted));
        } else {
            dirtyPlates.push_back(std::move(submitted));
        }
        return;
    }

    // 情況 2：若出餐口側邊有暫存待回收的髒盤子，空手玩家也可直接拿去洗碗槽
    if (!chef.hasItem() && !dirtyPlates.empty()) {
        chef.giveItem(std::move(dirtyPlates.back()));
        dirtyPlates.pop_back();
    }
}

void DeliveryCounter::update()
{
    // 一旦出餐口旁的工作檯空出來，自動將暫存的髒盤子放到旁邊檯面上
    if (!dirtyPlates.empty() && returnCounter && !returnCounter->hasItemOnStation()) {
        returnCounter->placeItem(std::move(dirtyPlates.back()));
        dirtyPlates.pop_back();
    }
}

void DeliveryCounter::draw()
{
    if (!shape) return;

    drawStationSprite("./assets/image/kitchen/station_delivery.png");

    // 若側邊有尚未退出的髒盤子，畫在出餐口右下角提示玩家
    if (!dirtyPlates.empty()) {
        float cx = shape->center_x();
        float cy = shape->center_y();
        dirtyPlates.back()->draw(static_cast<int>(cx + 6), static_cast<int>(cy + 4));
    }
}
