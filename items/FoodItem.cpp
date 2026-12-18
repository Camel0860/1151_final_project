#include "FoodItem.h"
#include <allegro5/allegro_primitives.h>

FoodItem::FoodItem(FoodType type)
    : type(type), state(FoodState::RAW)
{
}

void FoodItem::draw(int cx, int cy) const
{
    // 外框底色代表食材加工狀態（RAW / CHOPPED / COOKING / DONE / PLATED / BURNT）
    ALLEGRO_COLOR stateColor = al_map_rgb(200, 200, 200);
    switch (state) {
        case FoodState::RAW:     stateColor = al_map_rgb(180, 230, 180); break; // 淺綠：生食
        case FoodState::CHOPPED: stateColor = al_map_rgb(100, 200, 100); break; // 深綠：已切
        case FoodState::COOKING: stateColor = al_map_rgb(255, 180, 80);  break; // 橘色：烹煮中
        case FoodState::DONE:    stateColor = al_map_rgb(255, 230, 80);  break; // 黃色：完成
        case FoodState::PLATED:  stateColor = al_map_rgb(240, 240, 240); break; // 淺白：已裝盤
        case FoodState::BURNT:   stateColor = al_map_rgb(50, 50, 50);    break; // 深灰：燒焦
    }

    int half = (state == FoodState::PLATED) ? 10 : 14;
    al_draw_filled_rectangle(cx - half, cy - half, cx + half, cy + half, stateColor);
    al_draw_rectangle(cx - half, cy - half, cx + half, cy + half, al_map_rgb(40, 40, 40), 1.5f);

    // 中心圓點標示食材種類（燒焦時轉為黑灰），方便幾何色塊階段辨識配方
    if (state != FoodState::BURNT) {
        ALLEGRO_COLOR typeColor = al_map_rgb(200, 200, 200);
        switch (type) {
            case FoodType::LETTUCE: typeColor = al_map_rgb(70, 190, 70);   break;
            case FoodType::TOMATO:  typeColor = al_map_rgb(230, 70, 70);   break;
            case FoodType::MEAT:    typeColor = al_map_rgb(160, 70, 55);   break;
            case FoodType::BREAD:   typeColor = al_map_rgb(225, 180, 100); break;
            case FoodType::CHEESE:  typeColor = al_map_rgb(250, 215, 50);  break;
        }
        al_draw_filled_circle(cx, cy, 5.0f, typeColor);
    }
}
