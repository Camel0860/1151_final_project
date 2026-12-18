#ifndef PLATE_H_INCLUDED
#define PLATE_H_INCLUDED

#include <vector>
#include <string>
#include "FoodItem.h"

class Plate {
public:
    Plate();
    ~Plate();

    // 盤子狀態
    bool isDirty() const { return dirty; }
    void setDirty(bool d) { dirty = d; }

    // 裝入食材（回傳是否成功裝盤）
    bool addFood(FoodItem* food);

    // 取得目前盤上所有食材
    const std::vector<FoodItem*>& getContents() const { return contents; }
    bool isEmpty() const { return contents.empty(); }

    // 清空盤子（倒垃圾桶或出餐後呼叫）
    void clear();

    // 簡單判斷目前盤上的食材組成了哪道菜
    std::string getDishName() const;

    // 繪製盤子與裡面的食材
    void draw(int cx, int cy) const;

private:
    bool dirty;
    std::vector<FoodItem*> contents;
};

#endif