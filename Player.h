#ifndef PLAYER_H_INCLUDED
#define PLAYER_H_INCLUDED

#include "Object.h"
#include "items/Item.h"
#include "items/FoodItem.h"
#include "items/Plate.h"
#include "items/FireExtinguisher.h"
#include "shapes/Point.h"
#include <memory>

enum class FacingDir {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

class Player : public Object
{
public:
    Player();
    void update();
    void draw() override;

    // 統一手持道具介面（單手同時只能拿食材、盤子、滅火器三選一）
    bool hasItem() const { return heldItem != nullptr; }
    Item* getHeldItem() const { return heldItem.get(); }
    bool isHolding(ItemType type) const { return heldItem && heldItem->getItemType() == type; }
    void giveItem(std::unique_ptr<Item> item) { heldItem = std::move(item); }
    std::unique_ptr<Item> takeItem() { return std::move(heldItem); }

    // 安全轉型與所有權轉移輔助函式（避免各工作台重複寫 dynamic_cast）
    FoodItem* getHeldFood() const;
    Plate* getHeldPlate() const;
    FireExtinguisher* getHeldExtinguisher() const;
    std::unique_ptr<FoodItem> takeHeldFood();
    std::unique_ptr<Plate> takeHeldPlate();

    // 互動鍵是否處於「持續按住」狀態（供 Stove 滅火、Sink 洗碗、CuttingBoard 切菜進度使用）
    bool isInteractHeld() const { return interactHeld; }

    // 取得面朝方向與正前方互動座標
    FacingDir getFacingDir() const { return facingDir; }
    Point getInteractPoint() const;

    // 體力條介面（供 UI 讀取）
    float getStamina() const { return stamina; }
    float getMaxStamina() const { return maxStamina; }

    // 暫時保留原本模板的屬性，避免 Game.cpp / UI.cpp 編譯報錯
    int HP;
    int coin;

private:
    int coin_freq;
    int coin_increase;
    int coin_counter;

    // 廚師移動、衝刺與互動狀態
    float speed = 4.0f;
    float dashSpeed = 8.5f;
    float stamina = 100.0f;
    float maxStamina = 100.0f;
    bool prevInteractPressed = false;
    bool interactHeld = false;
    bool suppressHoldUntilRelease = false;

    FacingDir facingDir = FacingDir::DOWN;
    std::unique_ptr<Item> heldItem;
};

#endif
