#include "DeliveryCounter.h"
#include "../Player.h"
#include <allegro5/allegro_primitives.h>
#include "../data/DataCenter.h"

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

        // 用同一份訂單系統判定出餐，成功才加營業額。
        auto& order = DataCenter::get_instance()->orderSystem;
        if (order.submit(*submitted)) {
            deliveredCount++;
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
    WorkStation::draw();
    if (!shape) return;

    float cx = shape->center_x();
    float cy = shape->center_y();

    // 黃黑風格出餐口（暫代貼圖）
    al_draw_filled_rectangle(cx - 19, cy - 17, cx + 19, cy + 17, al_map_rgb(235, 195, 65));
    al_draw_rectangle(cx - 19, cy - 17, cx + 19, cy + 17, al_map_rgb(120, 90, 25), 2.5f);
    // 中間畫一個小鈴鐺圖示代表出餐
    al_draw_filled_circle(cx, cy, 8.0f, al_map_rgb(255, 240, 150));
    al_draw_circle(cx, cy, 8.0f, al_map_rgb(140, 110, 30), 1.5f);

    // 若側邊有尚未退出的髒盤子，畫在出餐口右下角提示玩家
    if (!dirtyPlates.empty()) {
        dirtyPlates.back()->draw(static_cast<int>(cx + 6), static_cast<int>(cy + 4));
    }
}
