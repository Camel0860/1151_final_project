#include "Stove.h"
#include "../Player.h"
#include <allegro5/allegro_primitives.h>

Stove::Stove(float x, float y, float w, float h)
    : WorkStation(x, y, w, h)
{
}

bool Stove::isBurnt() const
{
    return itemOnStation && itemOnStation->getState() == FoodState::BURNT;
}

void Stove::interact(Player& chef)
{
    // 若爐具起火，目前先阻擋一般互動（之後接上滅火器可在此判斷撲滅）
    if (isOnFire) return;

    // 情況 1：爐具是空的，廚師手上拿著東西 -> 放上去開始煮
    if (!itemOnStation && chef.hasItem()) {
        itemOnStation = chef.takeItem();
        cookFrames = 0;
        progress = 0.0f;

        if (itemOnStation->getState() == FoodState::RAW ||
            itemOnStation->getState() == FoodState::CHOPPED) {
            itemOnStation->setState(FoodState::COOKING);
        }
        return;
    }

    // 情況 2：爐具上有東西，廚師兩手空空 -> 拿走
    if (itemOnStation && !chef.hasItem()) {
        chef.giveItem(std::move(itemOnStation));
        cookFrames = 0;
        progress = 0.0f;
    }
}

void Stove::update()
{
    if (!itemOnStation || isOnFire) return;

    FoodState st = itemOnStation->getState();
    if (st == FoodState::COOKING || st == FoodState::DONE || st == FoodState::BURNT) {
        cookFrames++;

        if (cookFrames < timeToCook) {
            // 烹煮中：進度條 0.0 ~ 1.0
            progress = static_cast<float>(cookFrames) / timeToCook;
        }
        else if (cookFrames == timeToCook) {
            // 煮熟了
            itemOnStation->setState(FoodState::DONE);
            progress = 1.0f;
        }
        else if (cookFrames < timeToBurn) {
            // 熟後寬限期：進度維持滿格，提醒玩家趕快拿走
            progress = 1.0f;
        }
        else if (cookFrames == timeToBurn) {
            // 燒焦
            itemOnStation->setState(FoodState::BURNT);
            progress = 1.0f;
        }
        else if (cookFrames >= timeToFire) {
            // 起火
            isOnFire = true;
        }
    }
}

void Stove::draw()
{
    WorkStation::draw();
    if (!shape) return;

    float cx = shape->center_x();
    float cy = shape->center_y();

    // 畫深灰色瓦斯爐底座與爐口圓圈
    al_draw_filled_rectangle(cx - 18, cy - 18, cx + 18, cy + 18, al_map_rgb(70, 70, 75));
    al_draw_circle(cx, cy, 11.0f, al_map_rgb(200, 90, 40), 2.5f);

    // 畫上食材
    if (itemOnStation) {
        itemOnStation->draw();
    }

    // 燒焦或起火警示
    if (isOnFire) {
        al_draw_filled_circle(cx, cy - 6.0f, 12.0f, al_map_rgb(255, 110, 20));
        al_draw_filled_circle(cx, cy - 4.0f, 7.0f, al_map_rgb(255, 230, 50));
    }
    else if (isBurnt()) {
        al_draw_rectangle(cx - 22, cy - 22, cx + 22, cy + 22, al_map_rgb(230, 40, 40), 3.0f);
    }
    else if (itemOnStation && itemOnStation->getState() == FoodState::DONE) {
        // 煮熟提示（綠色外框）
        al_draw_rectangle(cx - 22, cy - 22, cx + 22, cy + 22, al_map_rgb(80, 230, 100), 3.0f);
    }
}