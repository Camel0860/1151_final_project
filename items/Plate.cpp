#include "Plate.h"
#include "../data/ImageCenter.h"
#include <allegro5/allegro.h>

Plate::Plate()
    : dirty(false)
{
}

bool Plate::canAddFood(const FoodItem* food) const
{
    if (!food || dirty || isFull()) return false;
    FoodState st = food->getState();
    return (st == FoodState::CHOPPED || st == FoodState::DONE);
}

bool Plate::addFood(std::unique_ptr<FoodItem> food)
{
    if (!canAddFood(food.get())) return false;
    food->setState(FoodState::PLATED);
    contents.push_back(std::move(food));
    return true;
}

void Plate::clear()
{
    contents.clear();
}

std::string Plate::getDishName() const
{
    if (contents.empty()) return "";

    bool hasLettuce = false, hasTomato = false;
    bool hasBread = false, hasMeat = false, hasCheese = false;

    for (const auto& item : contents) {
        switch (item->getType()) {
            case FoodType::LETTUCE: hasLettuce = true; break;
            case FoodType::TOMATO:  hasTomato = true;  break;
            case FoodType::BREAD:   hasBread = true;   break;
            case FoodType::MEAT:    hasMeat = true;    break;
            case FoodType::CHEESE:  hasCheese = true;  break;
        }
    }

    if (hasBread && hasMeat && hasCheese && contents.size() == 3) return "Cheeseburger";
    if (hasBread && hasMeat && hasLettuce && contents.size() == 3) return "ClassicBurger";
    if (hasLettuce && hasTomato && contents.size() == 2) return "Salad";
    return "Unknown";
}

void Plate::draw(int cx, int cy) const
{
    const char* imgPath = dirty
        ? "./assets/image/kitchen/plate_dirty.png"
        : "./assets/image/kitchen/plate_clean.png";
    ALLEGRO_BITMAP* bmp = ImageCenter::get_instance()->get(imgPath);
    if (bmp) {
        constexpr float size = 34.0f;
        al_draw_scaled_bitmap(
            bmp,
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

    // 疊層畫出盤上食材
    for (size_t i = 0; i < contents.size(); ++i) {
        contents[i]->draw(cx, cy - static_cast<int>(i) * 4);
    }
}
