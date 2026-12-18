#include "FireExtinguisher.h"
#include <allegro5/allegro_primitives.h>

void FireExtinguisher::draw(int cx, int cy) const
{
    // 紅色滅火器鋼瓶本體
    al_draw_filled_circle(cx, cy - 7, 8.0f, al_map_rgb(215, 45, 45));
    al_draw_filled_rectangle(cx - 8, cy - 7, cx + 8, cy + 13, al_map_rgb(215, 45, 45));
    al_draw_rectangle(cx - 8, cy - 7, cx + 8, cy + 13, al_map_rgb(120, 20, 20), 1.5f);

    // 瓶身白色警示標籤帶
    al_draw_filled_rectangle(cx - 7, cy - 1, cx + 7, cy + 4, al_map_rgb(245, 240, 220));

    // 上方深灰壓把與噴嘴
    al_draw_filled_rectangle(cx - 3, cy - 16, cx + 3, cy - 11, al_map_rgb(60, 60, 65));
    al_draw_filled_triangle(
        cx + 3, cy - 14,
        cx + 11, cy - 17,
        cx + 11, cy - 11,
        al_map_rgb(45, 45, 50)
    );
}
