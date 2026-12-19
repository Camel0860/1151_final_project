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
    // 裝盤後仍可取得原本的加工狀態，供訂單比對。
    FoodState getPreparedState() const {
        return state == FoodState::PLATED ? preparedState : state;
    }
    void setState(FoodState newState) {
        if (newState == FoodState::PLATED && state != FoodState::PLATED)
            preparedState = state;
        state = newState;
    }

private:
    FoodType type;
    FoodState state = FoodState::RAW;
    FoodState preparedState = FoodState::RAW;
};

#endif
