#ifndef PLAYER_H_INCLUDED
#define PLAYER_H_INCLUDED

#include "Object.h"
#include "items/FoodItem.h"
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

    // 給 WorkStation（食材箱、切菜板等）呼叫的手持物品介面
    bool hasItem() const { return holdingItem != nullptr; }
    void giveItem(std::unique_ptr<FoodItem> item) { holdingItem = std::move(item); }
    std::unique_ptr<FoodItem> takeItem() { return std::move(holdingItem); }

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

    FacingDir facingDir = FacingDir::DOWN;
    std::unique_ptr<FoodItem> holdingItem;
};

#endif