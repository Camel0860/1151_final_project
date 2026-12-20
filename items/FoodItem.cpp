#include "FoodItem.h"
#include "../data/ImageCenter.h"
#include <allegro5/allegro.h>

FoodItem::FoodItem(FoodType type)
    : type(type), state(FoodState::RAW)
{
}

void FoodItem::draw(int cx, int cy) const
{
    FoodState effState = getPreparedState();
    const char* imgPath = "./assets/image/food/lettuce.png";

    switch (type) {
        case FoodType::LETTUCE:
            imgPath = (effState == FoodState::RAW)
                ? "./assets/image/food/lettuce.png"
                : "./assets/image/food/lettuce_chopped.png";
            break;
        case FoodType::TOMATO:
            imgPath = (effState == FoodState::RAW)
                ? "./assets/image/food/tomato.png"
                : "./assets/image/food/tomato_sliced.png";
            break;
        case FoodType::MEAT:
            imgPath = (effState == FoodState::RAW)
                ? "./assets/image/food/meat.png"
                : "./assets/image/food/patty_raw.png";
            break;
        case FoodType::BREAD:
            imgPath = (effState == FoodState::RAW)
                ? "./assets/image/food/bread.png"
                : "./assets/image/food/bread_sliced.png";
            break;
        case FoodType::CHEESE:
            imgPath = (effState == FoodState::RAW)
                ? "./assets/image/food/cheese.png"
                : "./assets/image/food/cheese_diced.png";
            break;
    }

    ALLEGRO_BITMAP* bmp = ImageCenter::get_instance()->get(imgPath);
    if (!bmp) return;

    // 依烹煮／完成／燒焦狀態微調色調（讓熟肉排與燒焦炭塊在無獨立圖檔時也能一眼辨識）
    ALLEGRO_COLOR tint = al_map_rgb(255, 255, 255);
    if (state == FoodState::BURNT) {
        tint = al_map_rgb(45, 45, 45);
    } else if (state == FoodState::COOKING) {
        tint = al_map_rgb(245, 215, 185);
    } else if (effState == FoodState::DONE && type == FoodType::MEAT) {
        tint = al_map_rgb(165, 105, 70);
    }

    float size = (state == FoodState::PLATED) ? 26.0f : 30.0f;
    al_draw_tinted_scaled_bitmap(
        bmp,
        tint,
        0, 0,
        al_get_bitmap_width(bmp),
        al_get_bitmap_height(bmp),
        cx - size / 2.0f,
        cy - size / 2.0f,
        size,
        size,
        0
    );
}
