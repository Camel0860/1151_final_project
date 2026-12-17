#include "Plate.h"
#include <allegro5/allegro_primitives.h>
#include <algorithm>

Plate::Plate() : dirty(false) {}

Plate::~Plate() {
    clear();
}

bool Plate::addFood(FoodItem* food) {
    if (!food || dirty) return false;
    // 只允許裝入已切好或已煮熟的食材（可依你的 FoodState enum 微調）
    FoodState st = food->getState();
    if (st != FoodState::CHOPPED && st != FoodState::DONE) {
        return false;
    }
    food->setState(FoodState::PLATED);
    contents.push_back(food);
    return true;
}

void Plate::clear() {
    for (FoodItem* item : contents) {
        delete item;
    }
    contents.clear();
}

std::string Plate::getDishName() const {
    if (contents.empty()) return "";

    bool hasLettuce = false, hasTomato = false;
    bool hasBread = false, hasMeat = false, hasCheese = false;

    for (const FoodItem* item : contents) {
        switch (item->getType()) {
            case FoodType::LETTUCE: hasLettuce = true; break;
            case FoodType::TOMATO:  hasTomato = true;  break;
            case FoodType::BREAD:   hasBread = true;   break;
            case FoodType::MEAT:    hasMeat = true;    break;
            case FoodType::CHEESE:  hasCheese = true;  break;
            default: break;
        }
    }

    if (hasBread && hasMeat && hasCheese && contents.size() == 3) return "Cheeseburger";
    if (hasBread && hasMeat && hasLettuce && contents.size() == 3) return "ClassicBurger";
    if (hasLettuce && hasTomato && contents.size() == 2) return "Salad";
    return "Unknown";
}

void Plate::draw(int cx, int cy) const {
    if (dirty) {
        // 髒盤子：灰褐色底
        al_draw_filled_circle(cx, cy, 18, al_map_rgb(130, 110, 90));
        al_draw_circle(cx, cy, 18, al_map_rgb(70, 55, 40), 2.0f);
    } else {
        // 乾淨盤子：白底灰邊
        al_draw_filled_circle(cx, cy, 18, al_map_rgb(245, 245, 245));
        al_draw_circle(cx, cy, 18, al_map_rgb(180, 180, 180), 2.0f);
    }

    // 簡易疊層畫出盤上食材
    for (size_t i = 0; i < contents.size(); ++i) {
        contents[i]->draw(cx, cy - static_cast<int>(i) * 4);
    }
}