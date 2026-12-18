#ifndef FOOD_ITEM_H_INCLUDED
#define FOOD_ITEM_H_INCLUDED

#include "Item.h"

enum class FoodType {
    LETTUCE,
    TOMATO,
    MEAT,
    BREAD,
    CHEESE
};

enum class FoodState {
    RAW,      // 未處理
    CHOPPED,  // 已切割
    COOKING,  // 烹煮中
    DONE,     // 完成
    PLATED,   // 已裝盤
    BURNT     // 燒焦
};

class FoodItem : public Item {
public:
    FoodItem(FoodType type);
    using Item::draw;
    void draw(int cx, int cy) const override;
    ItemType getItemType() const override { return ItemType::FOOD; }

    FoodType getType() const { return type; }
    FoodState getState() const { return state; }
    void setState(FoodState newState) { state = newState; }

private:
    FoodType type;
    FoodState state = FoodState::RAW;
};

#endif
