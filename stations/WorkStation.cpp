#include "WorkStation.h"
#include "../Player.h"
#include "../Level.h"
#include "../data/DataCenter.h"
#include "../data/ImageCenter.h"
#include "../shapes/Rectangle.h"
#include <allegro5/allegro_primitives.h>

WorkStation::WorkStation(float x, float y, float w, float h)
    : progress(0.0f)
{
    shape.reset(new Rectangle(x, y, x + w, y + h));
}

bool WorkStation::placeItem(std::unique_ptr<Item> item)
{
    if (itemOnStation || !item) return false;
    itemOnStation = std::move(item);
    return true;
}

bool WorkStation::hasStealableItem() const
{
    if (!itemOnStation) return false;

    if (Plate* plate = getPlateOnStation()) {
        // 可偷取乾淨盤子或裝有料理的盤子（不偷水槽內待洗的髒盤）
        return !plate->isDirty();
    }

    if (FoodItem* food = getFoodOnStation()) {
        FoodState st = food->getState();
        switch (food->getType()) {
            case FoodType::LETTUCE:
            case FoodType::TOMATO:
            case FoodType::CHEESE:
                return st == FoodState::CHOPPED;
            case FoodType::MEAT:
                return (st == FoodState::CHOPPED || st == FoodState::DONE);
            case FoodType::BREAD:
                return false;
        }
    }

    return false;
}

std::unique_ptr<Item> WorkStation::stealItem()
{
    progress = 0.0f;
    return std::move(itemOnStation);
}

FoodItem* WorkStation::getFoodOnStation() const
{
    if (!itemOnStation || itemOnStation->getItemType() != ItemType::FOOD) return nullptr;
    return dynamic_cast<FoodItem*>(itemOnStation.get());
}

Plate* WorkStation::getPlateOnStation() const
{
    if (!itemOnStation || itemOnStation->getItemType() != ItemType::PLATE) return nullptr;
    return dynamic_cast<Plate*>(itemOnStation.get());
}

std::unique_ptr<FoodItem> WorkStation::takeFoodFromStation()
{
    FoodItem* food = getFoodOnStation();
    if (!food) return nullptr;
    itemOnStation.release();
    return std::unique_ptr<FoodItem>(food);
}

std::unique_ptr<Plate> WorkStation::takePlateFromStation()
{
    Plate* plate = getPlateOnStation();
    if (!plate) return nullptr;
    itemOnStation.release();
    return std::unique_ptr<Plate>(plate);
}

bool WorkStation::tryPlateTransfer(Player& chef)
{
    // 方向 1：玩家手持乾淨且未滿的盤子 + 工作台上有已處理完成（CHOPPED / DONE）的食材 -> 直接裝進玩家盤中
    Plate* heldPlate = chef.getHeldPlate();
    FoodItem* stationFood = getFoodOnStation();
    if (heldPlate && stationFood && heldPlate->canAddFood(stationFood)) {
        heldPlate->addFood(takeFoodFromStation());
        progress = 0.0f;
        return true;
    }

    // 方向 2：玩家手持已處理完成的食材 + 工作台上有乾淨且未滿的盤子 -> 放入桌上的盤中
    FoodItem* heldFood = chef.getHeldFood();
    Plate* stationPlate = getPlateOnStation();
    if (heldFood && stationPlate && stationPlate->canAddFood(heldFood)) {
        stationPlate->addFood(chef.takeHeldFood());
        return true;
    }

    return false;
}

Player* WorkStation::getInteractingChef() const
{
    DataCenter* DC = DataCenter::get_instance();
    if (!DC || !DC->player || !DC->level) return nullptr;
    if (!DC->player->isInteractHeld()) return nullptr;

    Point target = DC->player->getInteractPoint();
    if (DC->level->get_interactable_station(target, 45.0f) == this) {
        return DC->player;
    }
    return nullptr;
}

void WorkStation::drawStationSprite(const char* imgPath) const
{
    if (!shape || !imgPath) return;
    ALLEGRO_BITMAP* bmp = ImageCenter::get_instance()->get(imgPath);
    if (!bmp) return;

    float cx = shape->center_x();
    float cy = shape->center_y();
    constexpr float size = 40.0f;
    al_draw_scaled_bitmap(
        bmp,
        0, 0,
        al_get_bitmap_width(bmp),
        al_get_bitmap_height(bmp),
        cx - size / 2.0f,
        cy - size / 2.0f,
        size,
        size,
        0
    );
}

void WorkStation::drawItemOnStation() const
{
    if (!itemOnStation || !shape) return;
    itemOnStation->draw(static_cast<int>(shape->center_x()), static_cast<int>(shape->center_y()));
}

void WorkStation::drawProgressBar(ALLEGRO_COLOR fillColor) const
{
    if (progress <= 0.0f || !shape) return;

    float cx = shape->center_x();
    float cy = shape->center_y();
    float barW = 44.0f;
    float barH = 6.0f;
    float left = cx - barW / 2.0f;
    float top = cy - 34.0f;

    float ratio = (progress > 1.0f) ? 1.0f : progress;
    al_draw_filled_rectangle(left, top, left + barW, top + barH, al_map_rgb(50, 50, 50));
    al_draw_filled_rectangle(left, top, left + barW * ratio, top + barH, fillColor);
    al_draw_rectangle(left, top, left + barW, top + barH, al_map_rgb(20, 20, 20), 1.0f);
}

void WorkStation::draw()
{
    if (!shape) return;

    drawStationSprite("./assets/image/kitchen/station_counter.png");
    drawItemOnStation();
    drawProgressBar(al_map_rgb(80, 220, 100));
}
