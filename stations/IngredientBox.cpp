#include "IngredientBox.h"
#include "../Player.h"

IngredientBox::IngredientBox(float x, float y, float w, float h, FoodType foodType)
    : WorkStation(x, y, w, h), foodType(foodType)
{
}

void IngredientBox::interact(Player& chef)
{
    // 如果廚師目前兩手空空，就生成一個新的生食材給他
    if (!chef.hasItem()) {
        chef.giveItem(std::make_unique<FoodItem>(foodType));
    }
}

void IngredientBox::draw()
{
    if (!shape) return;

    const char* imgPath = "./assets/image/kitchen/station_box.png";
    switch (foodType) {
        case FoodType::LETTUCE: imgPath = "./assets/image/kitchen/lettuce_box.png"; break;
        case FoodType::TOMATO:  imgPath = "./assets/image/kitchen/tomato_box.png";  break;
        case FoodType::MEAT:    imgPath = "./assets/image/kitchen/meat_box.png";    break;
        case FoodType::BREAD:   imgPath = "./assets/image/kitchen/bread_box.png";   break;
        case FoodType::CHEESE:  imgPath = "./assets/image/kitchen/cheese_box.png";  break;
    }
    drawStationSprite(imgPath);
}
