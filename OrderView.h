#pragma once
#include "OrderSystem.h"
#include "data/FontCenter.h"
#include <allegro5/allegro_primitives.h>

// 既有視窗為 800 x 600，右側 200 像素放訂單。
inline void drawOrders(bool result) {
    const auto& o=orders();
    auto& fonts=FontCenter::get_instance()->caviar_dreams;
    auto body=fonts[FontSize::MEDIUM], title=fonts[FontSize::LARGE];
    auto ink=al_map_rgb(70,44,34), paper=al_map_rgb(255,243,215);
    auto green=al_map_rgb(36,114,86), red=al_map_rgb(184,57,40);
    const int center=ALLEGRO_ALIGN_CENTRE;
    if(result) {
        al_clear_to_color(green);
        al_draw_filled_rounded_rectangle(110,40,690,560,22,22,paper);
        al_draw_textf(title,ink,400,68,center,"Level %d   /   Results",o.level);
        al_draw_textf(title,green,400,131,center,"Score  %d",o.score);
        al_draw_textf(body,ink,400,188,center,"Stars  %d / 3",o.stars());
        al_draw_textf(body,ink,400,251,center,"Served  %d     Expired  %d",o.completed,o.missed);
        al_draw_textf(body,ink,400,301,center,"Wrong  %d     Best combo  %d",o.wrong,o.best);
        al_draw_text(body,green,400,369,center,"Star targets   150 / 300 / 500");
        al_draw_line(160,432,640,432,ink,1);
        al_draw_text(body,ink,400,465,center,"R   Retry       Enter   Levels");
        al_draw_text(body,ink,400,505,center,"Esc   Main menu");
        return;
    }
    al_draw_filled_rectangle(600,0,800,600,paper);
    int s=o.seconds(o.left);
    al_draw_textf(title,s<=10?red:ink,700,15,center,"%d:%02d",s/60,s%60);
    al_draw_textf(body,green,700,74,center,"Score  %d",o.score);
    al_draw_textf(body,ink,700,111,center,"Combo  %d",o.combo);
    int y=165;
    for(const auto& t:o.tickets) {
        auto color=t.left<=10*o.fps?red:green;
        al_draw_filled_rounded_rectangle(610,y,790,y+105,10,10,al_map_rgb(255,253,244));
        al_draw_text(body,ink,700,y+9,center,t.name);
        al_draw_textf(body,color,700,y+44,center,"%d s",o.seconds(t.left));
        al_draw_filled_rectangle(625,y+84,625+150.f*t.left/o.duration,y+91,color);
        y+=120;
    }
    if(o.notice && o.bonus) al_draw_textf(body,green,700,540,center,"+%d",o.bonus);
    else if(o.notice) al_draw_text(body,red,700,540,center,"Wrong dish");
}
