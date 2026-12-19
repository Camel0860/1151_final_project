#pragma once
#include "items/Plate.h"
#include <array>
#include <vector>
#include <cstdio>

struct OrderSystem {
    struct Ingredient {
        FoodType type;
        FoodState required;
    };

    struct Ticket {
        std::vector<Ingredient> recipe;
        const char* name;
        int price;
        int left;
    };
    std::array<Ticket, 3> tickets{};
    int fps=60, level=1, left=0, duration=0, next=0;
    // score ：本關營業額，由成功出餐累積。
    int score=0, completed=0, missed=0, wrong=0, combo=0, best=0;
    int notice=0, bonus=0;

    void refill(Ticket& t) {
        // 菜單格式：食材清單、菜名、基本售價、剩餘幀數。
        // 新增菜色只要在此加一筆。每道菜最多 Plate::MAX_ITEMS 份食材。
        static const std::vector<Ticket> menu = {
            {{{FoodType::LETTUCE, FoodState::CHOPPED}}, "Cut lettuce", 50, 0},
            {{{FoodType::TOMATO, FoodState::CHOPPED}}, "Cut tomato", 50, 0},
            {{{FoodType::MEAT, FoodState::DONE}}, "Cook meat", 50, 0},
            // 取消下方兩行的註解即可加入沙拉。
            // {{{FoodType::LETTUCE, FoodState::CHOPPED},
            //   {FoodType::TOMATO, FoodState::CHOPPED}}, "Salad", 80, 0},
        };
        t = menu[next++ % menu.size()];
        t.left = duration;
    }

    // 忽略裝盤順序，每份食材只能配對一次。
    bool matchRecipe(const Plate& plate, const Ticket& t) const {
        const auto& contents = plate.getContents();
        if (plate.isDirty() || contents.empty() || contents.size() != t.recipe.size())
            return false;

            std::array<bool, Plate::MAX_ITEMS> used{};
        for (const auto& ingredient : t.recipe) {
            bool found = false;
            for (std::size_t i = 0; i < contents.size(); ++i) {
                if (used[i]) continue;
                const auto& food = *contents[i];
                if (food.getType() == ingredient.type && food.getPreparedState() == ingredient.required) {
                    used[i] = true;
                    found = true;
                    break;
                }
            }
            if (!found) return false;
        }
        return true;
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
    bool submit(const Plate& plate) {
        if(left<=0 || plate.isDirty() || plate.isEmpty()) return false;

        Ticket* match=nullptr;
        
        // 同時符合多張訂單時，先完成最接近逾時的那張。
        for (auto& t : tickets) {
            if (t.left > 0 && matchRecipe(plate, t) &&
                (!match || t.left < match->left))
                match = &t;
        }
        notice=fps;
        if(!match) {
            ++wrong;
            combo=bonus=0;
            return false;
        }
        bonus=match->price+10*(combo<5 ? combo : 5);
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