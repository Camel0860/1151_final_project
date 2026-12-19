#include "IngredientBox.h"
#include "../Player.h"
#include <allegro5/allegro_primitives.h>

IngredientBox::IngredientBox(float x, float y, float w, float h, FoodType foodType)
    : WorkStation(x, y, w, h), foodType(foodType)
{
}

void IngredientBox::interact(Player& chef)
{
    // 之後修改 Player.h 時，會幫廚師加上 hasItem() 與 giveItem()
    // 邏輯：如果廚師目前兩手空空，就生成一個新的生食材給他
    if (!chef.hasItem()) {
        chef.giveItem(std::make_unique<FoodItem>(foodType));
    }
}

void IngredientBox::draw()
{
    if (!shape) return;

    drawStationSprite("./assets/image/kitchen/station_box.png");

    // 食材貼圖補齊前，暫用小色塊標示箱子內的食材種類
    float cx = shape->center_x();
    float cy = shape->center_y();
    ALLEGRO_COLOR color = al_map_rgb(180, 230, 180);
    switch (foodType) {
        case FoodType::LETTUCE: color = al_map_rgb(100, 210, 100); break;
        case FoodType::TOMATO:  color = al_map_rgb(230, 80, 80);   break;
        case FoodType::MEAT:    color = al_map_rgb(160, 70, 60);   break;
        case FoodType::BREAD:   color = al_map_rgb(230, 190, 110); break;
        case FoodType::CHEESE:  color = al_map_rgb(250, 220, 70);  break;
    }
    al_draw_filled_rectangle(cx - 9, cy - 9, cx + 9, cy + 9, color);
    al_draw_rectangle(cx - 9, cy - 9, cx + 9, cy + 9, al_map_rgb(50, 35, 25), 1.5f);
}