#ifndef PLATE_H_INCLUDED
#define PLATE_H_INCLUDED

#include <vector>
#include <string>
#include <memory>
#include "Item.h"
#include "FoodItem.h"

class Plate : public Item {
public:
    static constexpr size_t MAX_ITEMS = 4;

    Plate();
    ~Plate() override = default;

    using Item::draw;
    void draw(int cx, int cy) const override;
    ItemType getItemType() const override { return ItemType::PLATE; }

    // 盤子乾淨／髒污狀態
    bool isDirty() const { return dirty; }
    void setDirty(bool d) { dirty = d; }

    // 檢查與裝入食材（僅允許乾淨且未滿的盤子裝入 CHOPPED / DONE 食材）
    bool canAddFood(const FoodItem* food) const;
    bool addFood(std::unique_ptr<FoodItem> food);

    // 取得目前盤上所有食材
    const std::vector<std::unique_ptr<FoodItem>>& getContents() const { return contents; }
    bool isEmpty() const { return contents.empty(); }
    bool isFull() const { return contents.size() >= MAX_ITEMS; }

    // 清空盤內食材（倒垃圾桶或出餐後呼叫，不刪除盤子本身）
    void clear();

    // 簡單判斷目前盤上的食材組成了哪道菜
    std::string getDishName() const;

private:
    bool dirty;
    std::vector<std::unique_ptr<FoodItem>> contents;
};

#endif
