#pragma once
#include "items/Plate.h"
#include <array>
#include <vector>
#include <cstdio>
#include <random>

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

        const char* icon;  
    };
    std::array<Ticket, 3> tickets{};
    int fps=60, level=1, left=0, duration=0;
    // score ：本關營業額，由成功出餐累積。
    int score=0, completed=0, missed=0, wrong=0, combo=0, best=0;
    int notice=0, bonus=0;
    int sales=0, tips=0, fines=0;
    int expiredNotice=0;
    int totalFrames=0, target=150;
    static constexpr int lateFee=20;
    bool passed() const { return left==0 && score>=target; }

    void refill(Ticket& t) {
        // 菜單格式：食材清單、菜名、基本售價、剩餘幀數。
        // 新增菜色只要在此加一筆。每道菜最多 Plate::MAX_ITEMS 份食材。
        static const Ticket salad = {
            {{FoodType::LETTUCE, FoodState::CHOPPED}},
            "Salad",
            50,
            0,
            "assets/image/food/salad_bowl.png"
        };

        static const Ticket tomatosalad = {
            {{FoodType::LETTUCE, FoodState::CHOPPED},
            {FoodType::TOMATO, FoodState::CHOPPED}},
            "Tomato Salad",
            50,
            0,
            "assets/image/food/salad_t_bowl.png"
        };

        static const Ticket burger = {
            {{FoodType::BREAD, FoodState::RAW},
            {FoodType::MEAT, FoodState::DONE}},
            "Burger",
            50,
            0,
            "assets/image/food/b_m.png"
        };

        static const Ticket cheseburger = {
            {{FoodType::BREAD, FoodState::RAW},
            {FoodType::MEAT, FoodState::DONE},{FoodType::CHEESE, FoodState::CHOPPED}},
            "Cheese Burger",
            50,
            0,
            "assets/image/food/cheeseburger.png"
        };

        static const Ticket classicburger = {
            {{FoodType::BREAD, FoodState::RAW},
            {FoodType::MEAT, FoodState::DONE},
            {FoodType::TOMATO, FoodState::CHOPPED},
            {FoodType::LETTUCE, FoodState::CHOPPED}},
            "Classic Burger",
            50,
            0,
            "assets/image/food/classicburger.png"
        };

        // ===== 各關卡菜單 =====

        static const std::vector<Ticket> level1Menu = {
            salad, tomatosalad};

        static const std::vector<Ticket> level2Menu = {
            cheseburger, tomatosalad, classicburger};

        // ===== 根據關卡選擇菜單 =====

        const auto &menu = (level == 1) ? level1Menu : level2Menu;

        // ===== 隨機抽取訂單 =====

        static std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<std::size_t> pick(0, menu.size() - 1);

        t = menu[pick(rng)];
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
        totalFrames=(level==1 ? 60 : 150)*fps;
        left=totalFrames;
        target=(level==1 ? 100 : 250);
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
        sales+=match->price;
        tips+=bonus-match->price;
        ++completed;
        if(++combo>best) best=combo;
        refill(*match);
        return true;
    }
    void tick() {
        if(left<=0) return;
        if(notice>0) --notice;
        if(expiredNotice>0) --expiredNotice;
        --left; // 只處罰確實到期的訂單
        for(auto& t:tickets) {
            if(--t.left==0) {
                ++missed;
                fines+=lateFee;
                score-=lateFee;
                expiredNotice=fps;
                combo=0;
                if(left>0) t.left = duration;
            }
        }
    }
    int seconds(int frames) const { return (frames+fps-1)/fps; }
    // 星數與下一顆星共用同一組門檻（Level 1 為 60 秒教學關，門檻依比例縮短）。
    std::array<int, 3> starTargets() const {
        if (level == 1) {
            return {target, target + 80, target + 160};
        }
        return {target, target + 150, target + 350};
    }

    int stars() const {
        int count = 0;
        for (int threshold : starTargets())
            if (score >= threshold) ++count;
        return count;
    }

    int nextStarTarget() const {
        const int count = stars();
        return count == 3 ? 0 : starTargets()[count];
    }
};
inline OrderSystem& orders() {
    static OrderSystem current;
    return current;
}