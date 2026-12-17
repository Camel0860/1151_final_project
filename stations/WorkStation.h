#ifndef WORK_STATION_H_INCLUDED
#define WORK_STATION_H_INCLUDED

#include "../Object.h"
#include "../items/FoodItem.h"
#include <memory>

class Player; // 前置宣告，避免跟 Player.h 互相 include

class WorkStation : public Object {
public:
    WorkStation(float x, float y, float w, float h);
    virtual ~WorkStation() {}

    // 純虛擬函式：強制每個子類別（砧板、爐具、出餐口等）自己實作互動邏輯
    virtual void interact(Player& chef) = 0;

    // 虛擬函式：不是每個工作台都需要每幀更新（例如垃圾桶），所以給預設空實作
    virtual void update() {}

    // 畫出工作台本體與進度條（可依子類別需要覆寫）
    void draw() override;

    // 取得目前加工進度 (0.0 ~ 1.0)，方便畫進度條或給組員 A 的 UI 讀取
    float getProgress() const { return progress; }

protected:
    std::unique_ptr<FoodItem> itemOnStation; // 放在工作台上的食材
    float progress = 0.0f;                   // 加工進度（0.0 ~ 1.0）
};

#endif