#ifndef WORK_STATION_H_INCLUDED
#define WORK_STATION_H_INCLUDED

#include "../Object.h"
#include "../items/Item.h"
#include "../items/FoodItem.h"
#include "../items/Plate.h"
#include <allegro5/allegro.h>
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

    // 畫出工作台本體、桌面物品與進度條（可依子類別需要覆寫）
    void draw() override;

    // 取得目前加工進度 (0.0 ~ 1.0)，方便畫進度條或給組員 A 的 UI 讀取
    float getProgress() const { return progress; }

    // 查詢／外部放置桌面道具（例如出餐口將髒盤子退回旁邊的工作檯）
    bool hasItemOnStation() const { return itemOnStation != nullptr; }
    bool placeItem(std::unique_ptr<Item> item);

    // 供干擾老鼠判斷與偷取桌上物品（乾淨／裝料盤子、或已切好／煮熟的生菜番茄肉排起司）
    virtual bool hasStealableItem() const;
    virtual std::unique_ptr<Item> stealItem();

protected:
    // 安全型別查詢與轉移輔助函式（封裝 dynamic_cast，保持子類別簡潔）
    FoodItem* getFoodOnStation() const;
    Plate* getPlateOnStation() const;
    std::unique_ptr<FoodItem> takeFoodFromStation();
    std::unique_ptr<Plate> takePlateFromStation();

    // 共用裝盤邏輯：支援「手持乾淨盤裝桌面熟食」與「手持熟食放進桌面乾淨盤」雙向互動
    bool tryPlateTransfer(Player& chef);

    // 若玩家正對著此工作台且持續按住互動鍵（E / Space），回傳該 Player 指標，否則回傳 nullptr
    Player* getInteractingChef() const;

    // 繪製工作台貼圖、桌面上的道具與上方進度條
    void drawStationSprite(const char* imgPath) const;
    void drawItemOnStation() const;
    void drawProgressBar(ALLEGRO_COLOR fillColor) const;

protected:
    std::unique_ptr<Item> itemOnStation; // 放在工作台上的道具（食材、盤子或滅火器）
    float progress = 0.0f;               // 加工／清洗／滅火進度（0.0 ~ 1.0）
};

#endif
