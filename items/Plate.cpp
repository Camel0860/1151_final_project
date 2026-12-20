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

    // 禁止同一個盤子重複裝入相同種類的食材
    FoodType type = food->getType();
    for (const auto& item : contents) {
        if (item->getType() == type) {
            return false;
        }
    }

    // 依每種食材對應的合法加工狀態檢查（與 OrderSystem 配方完全一致）
    FoodState st = food->getState();
    switch (type) {
        case FoodType::BREAD:
            return st == FoodState::RAW;
        case FoodType::MEAT:
            return st == FoodState::DONE;
        case FoodType::LETTUCE:
        case FoodType::TOMATO:
        case FoodType::CHEESE:
            return st == FoodState::CHOPPED;
    }
    return false;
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
        FoodState st = item->getPreparedState();
        switch (item->getType()) {
            case FoodType::LETTUCE: if (st == FoodState::CHOPPED) hasLettuce = true; break;
            case FoodType::TOMATO:  if (st == FoodState::CHOPPED) hasTomato = true;  break;
            case FoodType::BREAD:   if (st == FoodState::RAW)     hasBread = true;   break;
            case FoodType::MEAT:    if (st == FoodState::DONE)    hasMeat = true;    break;
            case FoodType::CHEESE:  if (st == FoodState::CHOPPED) hasCheese = true;  break;
        }
    }

    if (hasBread && hasMeat && hasCheese && contents.size() == 3) return "Cheeseburger";
    if (hasBread && hasMeat && hasLettuce && hasTomato && contents.size() == 4) return "ClassicBurger";
    if (hasLettuce && hasTomato && contents.size() == 2) return "TomatoSalad";
    if (hasLettuce && contents.size() == 1) return "Salad";
    return "Unknown";
}

void Plate::draw(int cx, int cy) const
{
    const char* platePath = dirty
        ? "./assets/image/kitchen/plate_dirty.png"
        : "./assets/image/kitchen/plate_clean.png";
    ALLEGRO_BITMAP* plateBmp = ImageCenter::get_instance()->get(platePath);
    if (plateBmp) {
        constexpr float plateSize = 34.0f;
        al_draw_scaled_bitmap(
            plateBmp,
            0, 0,
            al_get_bitmap_width(plateBmp),
            al_get_bitmap_height(plateBmp),
            cx - plateSize / 2.0f,
            cy - plateSize / 2.0f,
            plateSize,
            plateSize,
            0
        );
    }

    if (contents.empty()) return;

    // 確認每份食材皆為合法狀態，才切換對應的漢堡／沙拉成品與半成品組合圖
    bool hasLettuce = false, hasTomato = false;
    bool hasBread = false, hasMeat = false, hasCheese = false;
    bool allValid = true;
    for (const auto& item : contents) {
        FoodState st = item->getPreparedState();
        switch (item->getType()) {
            case FoodType::LETTUCE:
                if (st == FoodState::CHOPPED) hasLettuce = true; else allValid = false;
                break;
            case FoodType::TOMATO:
                if (st == FoodState::CHOPPED) hasTomato = true; else allValid = false;
                break;
            case FoodType::BREAD:
                if (st == FoodState::RAW) hasBread = true; else allValid = false;
                break;
            case FoodType::MEAT:
                if (st == FoodState::DONE) hasMeat = true; else allValid = false;
                break;
            case FoodType::CHEESE:
                if (st == FoodState::CHOPPED) hasCheese = true; else allValid = false;
                break;
        }
    }

    const char* comboPath = nullptr;
    size_t count = contents.size();
    if (allValid && !hasBread && !hasMeat && !hasCheese) {
        if (count == 1 && hasLettuce) comboPath = "./assets/image/food/salad.png";
        else if (count == 2 && hasLettuce && hasTomato) comboPath = "./assets/image/food/salad_t.png";
    } else if (allValid && hasBread) {
        if (count == 2) {
            if (hasLettuce)      comboPath = "./assets/image/food/b_l.png";
            else if (hasTomato)  comboPath = "./assets/image/food/b_t.png";
            else if (hasMeat)    comboPath = "./assets/image/food/b_m.png";
            else if (hasCheese)  comboPath = "./assets/image/food/b_c.png";
        } else if (count == 3) {
            if (hasMeat && hasCheese)       comboPath = "./assets/image/food/cheeseburger.png";
            else if (hasLettuce && hasMeat) comboPath = "./assets/image/food/b_lm.png";
            else if (hasTomato && hasMeat)  comboPath = "./assets/image/food/b_tm.png";
            else if (hasLettuce && hasTomato) comboPath = "./assets/image/food/b_lt.png";
        } else if (count == 4) {
            if (hasMeat && hasLettuce && hasTomato) comboPath = "./assets/image/food/classicburger.png";
            else if (hasMeat && hasCheese && (hasLettuce || hasTomato)) comboPath = "./assets/image/food/b_all.png";
        }
    }

    if (comboPath) {
        ALLEGRO_BITMAP* comboBmp = ImageCenter::get_instance()->get(comboPath);
        if (comboBmp) {
            constexpr float dishSize = 30.0f;
            al_draw_scaled_bitmap(
                comboBmp,
                0, 0,
                al_get_bitmap_width(comboBmp),
                al_get_bitmap_height(comboBmp),
                cx - dishSize / 2.0f,
                cy - dishSize / 2.0f - 2.0f,
                dishSize,
                dishSize,
                0
            );
            return;
        }
    }

    // 其他尚未對應專屬組合圖的中間狀態，改以疊層繪製各食材
    for (size_t i = 0; i < contents.size(); ++i) {
        contents[i]->draw(cx, cy - static_cast<int>(i) * 4);
    }
}
