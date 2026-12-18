#include "Plate.h"
#include <allegro5/allegro_primitives.h>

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
    if (dirty) {
        // 髒盤子：灰褐色底 + 污漬點
        al_draw_filled_circle(cx, cy, 17, al_map_rgb(135, 110, 85));
        al_draw_circle(cx, cy, 17, al_map_rgb(70, 55, 40), 2.0f);
        al_draw_filled_circle(cx - 5, cy - 3, 3, al_map_rgb(95, 75, 55));
        al_draw_filled_circle(cx + 4, cy + 4, 2.5f, al_map_rgb(95, 75, 55));
    } else {
        // 乾淨盤子：白底灰邊與內圈
        al_draw_filled_circle(cx, cy, 17, al_map_rgb(248, 248, 248));
        al_draw_circle(cx, cy, 17, al_map_rgb(160, 160, 165), 2.0f);
        al_draw_circle(cx, cy, 12, al_map_rgb(215, 215, 220), 1.0f);
    }

    // 疊層畫出盤上食材
    for (size_t i = 0; i < contents.size(); ++i) {
        contents[i]->draw(cx, cy - static_cast<int>(i) * 4);
    }
}
