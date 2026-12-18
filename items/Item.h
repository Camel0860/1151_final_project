#ifndef ITEM_H_INCLUDED
#define ITEM_H_INCLUDED

#include "../Object.h"
#include "../shapes/Rectangle.h"

enum class ItemType {
    FOOD,
    PLATE,
    EXTINGUISHER
};

/**
 * @brief 所有可手持／桌面放置道具的抽象基底類別（繼承自 Object）
 * @details 統一管理食材（FoodItem）、盤子（Plate）與滅火器（FireExtinguisher）的多型介面。
 */
class Item : public Object {
public:
    Item() {
        shape.reset(new Rectangle(0, 0, 32, 32));
    }
    virtual ~Item() {}

    // 純虛擬函式：回傳道具種類，供系統辨識多型子類別
    virtual ItemType getItemType() const = 0;

    // 純虛擬函式：在指定中心座標 (cx, cy) 繪製該道具
    virtual void draw(int cx, int cy) const = 0;

    // 實作 Object::draw()，轉呼叫帶座標的多型繪製介面
    void draw() override {
        if (!shape) return;
        draw(static_cast<int>(shape->center_x()), static_cast<int>(shape->center_y()));
    }
};

#endif
