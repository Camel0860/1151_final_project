#include "CuttingBoard.h"
#include "../Player.h"
#include <allegro5/allegro_primitives.h>

CuttingBoard::CuttingBoard(float x, float y, float w, float h)
    : WorkStation(x, y, w, h)
{
}

void CuttingBoard::advanceChop(float delta)
{
    FoodItem* food = getFoodOnStation();
    if (!food || food->getState() != FoodState::RAW) return;

    progress += delta;
    if (progress >= 1.0f) {
        progress = 0.0f;
        food->setState(FoodState::CHOPPED);
    }
}

void CuttingBoard::interact(Player& chef)
{
    // 情況 1：玩家拿著乾淨盤子，且砧板上有已切好的食材 -> 直接裝盤
    if (tryPlateTransfer(chef)) {
        return;
    }

    // 情況 2：砧板是空的，且廚師手上拿著「食材」（拒絕盤子或滅火器上砧板） -> 放上去
    if (!itemOnStation && chef.isHolding(ItemType::FOOD)) {
        itemOnStation = chef.takeItem();
        progress = 0.0f;
        return;
    }

    // 情況 3：砧板上有食材，且廚師空手
    FoodItem* food = getFoodOnStation();
    if (food && !chef.hasItem()) {
        if (food->getState() == FoodState::RAW) {
            // 尚未切完 -> 推進切菜進度
            advanceChop(chopStep);
        } else {
            // 已經處理完成 -> 拿回手上
            chef.giveItem(std::move(itemOnStation));
            progress = 0.0f;
        }
    }
}

void CuttingBoard::update()
{
    FoodItem* food = getFoodOnStation();
    if (!food || food->getState() != FoodState::RAW) return;

    // 支援站在砧板前空手「按住互動鍵」持續切菜
    Player* chef = getInteractingChef();
    if (chef && !chef->hasItem()) {
        advanceChop(chopHoldRate);
    }
}

void CuttingBoard::draw()
{
    WorkStation::draw();
    if (!shape) return;

    // 在工作台表面畫一塊淺木色切菜板
    float cx = shape->center_x();
    float cy = shape->center_y();
    al_draw_filled_rectangle(cx - 16, cy - 12, cx + 16, cy + 12, al_map_rgb(220, 195, 155));
    al_draw_rectangle(cx - 16, cy - 12, cx + 16, cy + 12, al_map_rgb(150, 120, 85), 1.5f);

    drawItemOnStation();
}
