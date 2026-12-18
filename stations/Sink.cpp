#include "Sink.h"
#include "../Player.h"
#include <allegro5/allegro_primitives.h>

Sink::Sink(float x, float y, float w, float h)
    : WorkStation(x, y, w, h),
      washDuration(1.5f)
{
}

bool Sink::putDirtyPlate(std::unique_ptr<Plate> plate)
{
    if (!plate || !plate->isDirty() || itemOnStation != nullptr) {
        return false;
    }
    itemOnStation = std::move(plate);
    progress = 0.0f;
    return true;
}

void Sink::washStep(float dt)
{
    Plate* plate = getPlateOnStation();
    if (!plate || !plate->isDirty()) return;

    progress += dt / washDuration;
    if (progress >= 1.0f) {
        progress = 0.0f;
        plate->setDirty(false);
        plate->clear();
    }
}

void Sink::interact(Player& chef)
{
    // 情況 1：洗碗槽為空，且玩家拿著髒盤子 -> 放入槽內待洗
    if (!itemOnStation) {
        Plate* heldPlate = chef.getHeldPlate();
        if (heldPlate && heldPlate->isDirty()) {
            putDirtyPlate(chef.takeHeldPlate());
        }
        return;
    }

    // 情況 2：洗碗槽內有盤子，且玩家空手
    Plate* sinkPlate = getPlateOnStation();
    if (sinkPlate && !chef.hasItem()) {
        if (sinkPlate->isDirty()) {
            // 單次按鍵推進部分進度（亦支援在 update 中按住持續清洗）
            washStep(0.35f);
        } else {
            // 已清洗乾淨 -> 取出乾淨盤子
            chef.giveItem(std::move(itemOnStation));
            progress = 0.0f;
        }
    }
}

void Sink::update()
{
    Plate* sinkPlate = getPlateOnStation();
    if (!sinkPlate || !sinkPlate->isDirty()) return;

    // 玩家空手站在洗碗槽前按住互動鍵（E / Space）時持續清洗
    Player* chef = getInteractingChef();
    if (chef && !chef->hasItem()) {
        washStep(1.0f / 60.0f);
    }
}

void Sink::draw()
{
    WorkStation::draw();
    if (!shape) return;

    float cx = shape->center_x();
    float cy = shape->center_y();

    // 不鏽鋼外框與藍色水槽
    al_draw_filled_rectangle(cx - 17, cy - 17, cx + 17, cy + 17, al_map_rgb(175, 185, 195));
    al_draw_filled_rectangle(cx - 14, cy - 13, cx + 14, cy + 14, al_map_rgb(80, 150, 200));
    al_draw_filled_rectangle(cx - 3, cy - 18, cx + 3, cy - 12, al_map_rgb(110, 120, 130));

    drawItemOnStation();
    drawProgressBar(al_map_rgb(90, 205, 255));
}
