#include "Stove.h"
#include "../Player.h"
#include <allegro5/allegro_primitives.h>
#include <algorithm>

Stove::Stove(float x, float y, float w, float h)
    : WorkStation(x, y, w, h)
{
}

bool Stove::isBurnt() const
{
    FoodItem* food = getFoodOnStation();
    return food && food->getState() == FoodState::BURNT;
}

void Stove::extinguish()
{
    isOnFire = false;
    cookFrames = 0;
    progress = 0.0f;
    itemOnStation.reset(); // 撲滅火焰並清除燒焦殘渣，重置爐具狀態
}

void Stove::interact(Player& chef)
{
    // 若爐具起火，阻擋一般放置／拿取互動（需手持滅火器按住互動鍵於 update() 滅火）
    if (isOnFire) return;

    // 情況 1：玩家拿著乾淨盤子，且爐上有煮熟（DONE）的食材 -> 直接裝入盤中
    if (tryPlateTransfer(chef)) {
        cookFrames = 0;
        progress = 0.0f;
        return;
    }

    // 情況 2：爐具是空的，廚師手上拿著「食材」 -> 放上去開始煮
    if (!itemOnStation && chef.isHolding(ItemType::FOOD)) {
        itemOnStation = chef.takeItem();
        cookFrames = 0;
        progress = 0.0f;

        FoodItem* food = getFoodOnStation();
        if (food && (food->getState() == FoodState::RAW || food->getState() == FoodState::CHOPPED)) {
            food->setState(FoodState::COOKING);
        }
        return;
    }

    // 情況 3：爐具上有食材，廚師空手 -> 拿走（包含燒焦食材可拿去丟垃圾桶）
    if (itemOnStation && !chef.hasItem()) {
        chef.giveItem(std::move(itemOnStation));
        cookFrames = 0;
        progress = 0.0f;
    }
}

void Stove::update()
{
    // 起火狀態：偵測玩家是否手持滅火器並站在面前按住互動鍵（E / Space）
    if (isOnFire) {
        Player* chef = getInteractingChef();
        if (chef && chef->isHolding(ItemType::EXTINGUISHER)) {
            progress += extinguishRate;
            if (progress >= 1.0f) {
                extinguish();
            }
        } else if (progress > 0.0f) {
            progress = std::max(0.0f, progress - extinguishDecay);
        }
        return;
    }

    FoodItem* food = getFoodOnStation();
    if (!food) return;

    FoodState st = food->getState();
    if (st == FoodState::COOKING || st == FoodState::DONE || st == FoodState::BURNT) {
        cookFrames++;

        if (cookFrames < timeToCook) {
            // 烹煮中：進度條 0.0 ~ 1.0
            progress = static_cast<float>(cookFrames) / timeToCook;
        }
        else if (cookFrames == timeToCook) {
            // 煮熟了
            food->setState(FoodState::DONE);
            progress = 1.0f;
        }
        else if (cookFrames < timeToBurn) {
            // 熟後寬限期：進度維持滿格，提醒玩家趕快拿走
            progress = 1.0f;
        }
        else if (cookFrames == timeToBurn) {
            // 燒焦
            food->setState(FoodState::BURNT);
            progress = 1.0f;
        }
        else if (cookFrames >= timeToFire) {
            // 起火：切換為起火狀態，並將 progress 歸零供滅火進度條使用
            isOnFire = true;
            progress = 0.0f;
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
    al_draw_filled_rectangle(cx - 17, cy - 17, cx + 17, cy + 17, al_map_rgb(70, 70, 75));
    al_draw_circle(cx, cy, 11.0f, al_map_rgb(200, 90, 40), 2.5f);

    drawItemOnStation();

    // 起火、燒焦或煮熟警示
    if (isOnFire) {
        // 明顯的火焰圖示與紅色警示外框
        al_draw_rectangle(cx - 20, cy - 20, cx + 20, cy + 20, al_map_rgb(255, 50, 30), 3.0f);
        al_draw_filled_triangle(cx - 13, cy + 4, cx + 13, cy + 4, cx, cy - 19, al_map_rgb(255, 90, 20));
        al_draw_filled_circle(cx, cy + 2.0f, 12.0f, al_map_rgb(255, 110, 20));
        al_draw_filled_circle(cx, cy + 4.0f, 7.0f, al_map_rgb(255, 230, 50));

        // 噴灑滅火時覆蓋水藍色進度條，清楚區分烹煮與滅火
        drawProgressBar(al_map_rgb(70, 205, 255));
    }
    else if (isBurnt()) {
        al_draw_rectangle(cx - 20, cy - 20, cx + 20, cy + 20, al_map_rgb(230, 40, 40), 3.0f);
    }
    else if (FoodItem* food = getFoodOnStation(); food && food->getState() == FoodState::DONE) {
        // 煮熟提示（綠色外框）
        al_draw_rectangle(cx - 20, cy - 20, cx + 20, cy + 20, al_map_rgb(80, 230, 100), 3.0f);
    }
}
