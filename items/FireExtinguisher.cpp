#include "FireExtinguisher.h"
#include "../data/ImageCenter.h"
#include <allegro5/allegro.h>

void FireExtinguisher::draw(int cx, int cy) const
{
    ALLEGRO_BITMAP* bmp = ImageCenter::get_instance()->get("./assets/image/kitchen/fire_extinguisher.png");
    if (!bmp) return;

    constexpr float size = 32.0f;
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
