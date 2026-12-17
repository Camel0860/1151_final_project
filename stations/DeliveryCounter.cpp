#include "DeliveryCounter.h"
#include "../Player.h"
#include <allegro5/allegro_primitives.h>

DeliveryCounter::DeliveryCounter(float x, float y, float w, float h)
    : WorkStation(x, y, w, h)
{
}

void DeliveryCounter::interact(Player& chef)
{
    if (!chef.hasItem()) return;

    auto dish = chef.takeItem();

    // 之後對接組員 A 時，把這裡換成呼叫訂單比對函式（例如 DataCenter 的 submitOrder）
    // 目前先做基礎判定：完成或已裝盤的料理加 50 分，其他算失敗不加分
    if (dish->getState() == FoodState::DONE || dish->getState() == FoodState::PLATED) {
        chef.coin += 50;
        deliveredCount++;
    }
}

void DeliveryCounter::draw()
{
    WorkStation::draw();
    if (!shape) return;

    float cx = shape->center_x();
    float cy = shape->center_y();

    // 黃黑條紋風格出餐口（暫代貼圖）
    al_draw_filled_rectangle(cx - 22, cy - 18, cx + 22, cy + 18, al_map_rgb(235, 195, 65));
    al_draw_rectangle(cx - 22, cy - 18, cx + 22, cy + 18, al_map_rgb(120, 90, 25), 2.5f);
    // 中間畫一個小鈴鐺圖示代表出餐
    al_draw_filled_circle(cx, cy, 8.0f, al_map_rgb(255, 240, 150));
    al_draw_circle(cx, cy, 8.0f, al_map_rgb(140, 110, 30), 1.5f);
}