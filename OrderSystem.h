#pragma once
#include "items/FoodItem.h"
#include <array>

struct OrderSystem {
    struct Ticket {
        FoodType type;
        FoodState required;
        const char* name;
        int left;
    };
    std::array<Ticket, 3> tickets{};
    int fps=60, level=1, left=0, duration=0, next=0;
    int score=0, completed=0, missed=0, wrong=0, combo=0, best=0;
    int notice=0, bonus=0;

    void refill(Ticket& t) {
        // 每次輪替菜色，允許同時有多張相同的訂單。
        switch(next++ % 3) {
            case 0: t={FoodType::LETTUCE, FoodState::CHOPPED,"Cut lettuce",duration}; break;
            case 1: t={FoodType::TOMATO, FoodState::CHOPPED,"Cut tomato",duration}; break;
            default: t={FoodType::MEAT, FoodState::DONE,"Cook meat",duration};
        }
    }
    void start(int number, int rate) {
        *this = OrderSystem{};
        level=number;
        fps=rate;
        left=120*fps;
        duration=(level==1 ? 45 : 35)*fps;
        for (int i=0;i<3;++i) {
            refill(tickets[i]);
            tickets[i].left -= (2-i)*5*fps;
        }
    }
    bool submit(FoodType type, FoodState state) {
        if(left<=0) return false;
        Ticket* match=nullptr;
        for(auto& t:tickets)
            if(t.type==type && t.required==state && (!match || t.left<match->left))
                match=&t;
        notice=fps;
        if(!match) {
            ++wrong;
            combo=bonus=0;
            return false;
        }
        bonus=50+10*(combo<5 ? combo : 5);
        score+=bonus;
        ++completed;
        if(++combo>best) best=combo;
        refill(*match);
        return true;
    }
    void tick() {
        if(left<=0) return;
        if(notice>0) --notice;
        if(--left==0) return; // 結束時不把尚未過期的訂單算成漏單
        for(auto& t:tickets) {
            if(--t.left==0) {
                ++missed;
                combo=0;
                refill(t);
            }
        }
    }
    int seconds(int frames) const { return (frames+fps-1)/fps; }
    int stars() const { return (score>=150)+(score>=300)+(score>=500); }
};
inline OrderSystem& orders() {
    static OrderSystem current;
    return current;
}
