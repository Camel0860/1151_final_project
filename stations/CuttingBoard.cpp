#include "CuttingBoard.h"
#include "../Player.h"
#include <allegro5/allegro_primitives.h>

CuttingBoard::CuttingBoard(float x, float y, float w, float h)
    : WorkStation(x, y, w, h)
{
}

void CuttingBoard::interact(Player& chef)
{
    // 情況 1：砧板是空的，且廚師手上拿著東西 -> 放上去
    if (!itemOnStation && chef.hasItem()) {
        itemOnStation = chef.takeItem();
        progress = 0.0f;
        return;
    }

    // 情況 2：砧板上有東西，且廚師兩手空空
    if (itemOnStation && !chef.hasItem()) {
        if (itemOnStation->getState() == FoodState::RAW) {
            // 還沒切完 -> 增加切菜進度
            progress += chopStep;
            if (progress >= 1.0f) {
                progress = 0.0f;
                itemOnStation->setState(FoodState::CHOPPED);
            }
        } else {
            // 已經切好了 -> 拿回手上
            chef.giveItem(std::move(itemOnStation));
            progress = 0.0f;
        }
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

    // 因為畫了板子，如果上面有食材要再畫一次蓋在板子上方
    if (itemOnStation) {
        itemOnStation->draw();
    }
}