#include "FoodItem.h"
#include "../shapes/Rectangle.h"
#include <allegro5/allegro_primitives.h>

FoodItem::FoodItem(FoodType type)
    : type(type), state(FoodState::RAW)
{
    // 先給一個暫時的 32x32 矩形碰撞箱，之後可以依圖片大小調整
    shape.reset(new Rectangle(0, 0, 32, 32));
}

void FoodItem::draw()
{
    if (!shape) return;
    draw(static_cast<int>(shape->center_x()), static_cast<int>(shape->center_y()));
}

void FoodItem::draw(int cx, int cy) const {
    if (!shape) return;

    // 暫時用不同顏色的方塊代表不同狀態（方便先測試邏輯）
    ALLEGRO_COLOR color = al_map_rgb(200, 200, 200);
    switch (state) {
        case FoodState::RAW:     color = al_map_rgb(180, 230, 180); break; // 淺綠：生食
        case FoodState::CHOPPED: color = al_map_rgb(100, 200, 100); break; // 深綠：已切
        case FoodState::COOKING: color = al_map_rgb(255, 180, 80);  break; // 橘色：烹煮中
        case FoodState::DONE:    color = al_map_rgb(255, 230, 80);  break; // 黃色：完成
        case FoodState::PLATED:  color = al_map_rgb(255, 255, 255); break; // 白色：已裝盤
        case FoodState::BURNT:   color = al_map_rgb(50, 50, 50);    break; // 深灰：燒焦
    }

    al_draw_filled_rectangle(
        cx - 16, cy - 16,
        cx + 16, cy + 16,
        color
    );
}