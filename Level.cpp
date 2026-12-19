#include "Level.h"
#include <string>
#include <cmath>
#include "Utils.h"
#include "monsters/Monster.h"
#include "data/DataCenter.h"
#include <allegro5/allegro_primitives.h>
#include "shapes/Point.h"
#include "shapes/Rectangle.h"
#include <array>

// 引入所有工作台子類別與初始盤子
#include "stations/IngredientBox.h"
#include "stations/CuttingBoard.h"
#include "stations/Stove.h"
#include "stations/TrashCan.h"
#include "stations/DeliveryCounter.h"
#include "stations/Sink.h"
#include "stations/WorkCounter.h"
#include "stations/ExtinguisherStand.h"
#include "items/Plate.h"

using namespace std;

namespace LevelSetting {
	constexpr char level_path_format[] = "./assets/level/LEVEL%d.txt";
	constexpr array<int, 4> grid_size = {
		40, 40, 40, 40
	};
	constexpr int monster_spawn_rate = 90;
};

void
Level::init() {
	level = -1;
	grid_w = -1;
	grid_h = -1;
	monster_spawn_counter = 0;
	stations.clear();
}

void
Level::load_level(int lvl) {
	DataCenter *DC = DataCenter::get_instance();

	char buffer[50];
	sprintf(buffer, LevelSetting::level_path_format, lvl);
	FILE *f = fopen(buffer, "r");
	GAME_ASSERT(f != nullptr, "cannot find level.");
	level = lvl;
	grid_w = DC->game_field_length / LevelSetting::grid_size[lvl];
	grid_h = DC->game_field_length / LevelSetting::grid_size[lvl];
	num_of_monsters.clear();
	road_path.clear();

	int num;
	fscanf(f, "%d", &num);
	for(size_t i = 0; i < static_cast<size_t>(MonsterType::MONSTERTYPE_MAX); ++i) {
		fscanf(f, "%d", &num);
		num_of_monsters.emplace_back(num);
	}

	while(fscanf(f, "%d", &num) != EOF) {
		int w = num % grid_w;
		int h = num / grid_h;
		road_path.emplace_back(w, h);
	}
	fclose(f);

	// 載入關卡時一併建立廚房設備
	init_kitchen(lvl);

	debug_log("<Level> load level %d.\n", lvl);
}

void
Level::init_kitchen(int lvl) {
	stations.clear();
	float size = (lvl >= 0 && lvl < 4) ? static_cast<float>(LevelSetting::grid_size[lvl]) : 40.0f;

	// 輔助 lambda：用網格座標 (gx, gy) 快速建立工作台
	auto grid_pos = [size](int gx, int gy) -> pair<float, float> {
		return { gx * size, gy * size };
	};

	// 上排：食材箱區（生菜、番茄、肉排、麵包、起司）、備料檯與右上角落滅火器架
	auto [bx1, by1] = grid_pos(2, 2);
	auto [bx2, by2] = grid_pos(3, 2);
	auto [bx3, by3] = grid_pos(4, 2);
	auto [bx4, by4] = grid_pos(5, 2);
	auto [bx5, by5] = grid_pos(6, 2);
	auto [wcx0, wcy0] = grid_pos(8, 2);
	auto [ex, ey] = grid_pos(10, 2);
	stations.push_back(make_unique<IngredientBox>(bx1, by1, size, size, FoodType::LETTUCE));
	stations.push_back(make_unique<IngredientBox>(bx2, by2, size, size, FoodType::TOMATO));
	stations.push_back(make_unique<IngredientBox>(bx3, by3, size, size, FoodType::MEAT));
	stations.push_back(make_unique<IngredientBox>(bx4, by4, size, size, FoodType::BREAD));
	stations.push_back(make_unique<IngredientBox>(bx5, by5, size, size, FoodType::CHEESE));
	stations.push_back(make_unique<WorkCounter>(wcx0, wcy0, size, size));
	stations.push_back(make_unique<ExtinguisherStand>(ex, ey, size, size));

	// 左排：切菜板與垃圾桶
	auto [cx1, cy1] = grid_pos(2, 5);
	auto [cx2, cy2] = grid_pos(2, 6);
	auto [tx, ty]   = grid_pos(2, 8);
	stations.push_back(make_unique<CuttingBoard>(cx1, cy1, size, size));
	stations.push_back(make_unique<CuttingBoard>(cx2, cy2, size, size));
	stations.push_back(make_unique<TrashCan>(tx, ty, size, size));

	// 右排：爐具與洗碗槽
	auto [sx1, sy1] = grid_pos(10, 4);
	auto [sx2, sy2] = grid_pos(10, 5);
	auto [skx, sky] = grid_pos(10, 7);
	stations.push_back(make_unique<Stove>(sx1, sy1, size, size));
	stations.push_back(make_unique<Stove>(sx2, sy2, size, size));
	stations.push_back(make_unique<Sink>(skx, sky, size, size));

	// 下排：初始擺有乾淨盤子的工作檯、出餐口，以及出餐口旁的髒盤回收工作檯
	auto [wcx1, wcy1] = grid_pos(4, 10);
	auto [wcx2, wcy2] = grid_pos(5, 10);
	auto [dx, dy]     = grid_pos(6, 10);
	auto [rcx, rcy]   = grid_pos(7, 10);
	stations.push_back(make_unique<WorkCounter>(wcx1, wcy1, size, size, make_unique<Plate>()));
	stations.push_back(make_unique<WorkCounter>(wcx2, wcy2, size, size, make_unique<Plate>()));

	auto delivery = make_unique<DeliveryCounter>(dx, dy, size, size);
	auto returnCounter = make_unique<WorkCounter>(rcx, rcy, size, size);
	delivery->setReturnCounter(returnCounter.get());
	stations.push_back(std::move(delivery));
	stations.push_back(std::move(returnCounter));
}

void
Level::update() {
	// 更新所有廚房工作台（例如爐具烹煮/燒焦計時）
	for (auto &st : stations) {
		st->update();
	}
	/*
	// 保留原本怪物生成（之後確定不需要偷吃鼠/顧客沿用 Monster 時再移除）
	if(monster_spawn_counter) {
		monster_spawn_counter--;
		return;
	}
	DataCenter *DC = DataCenter::get_instance();

	for(size_t i = 0; i < num_of_monsters.size(); ++i) {
		if(num_of_monsters[i] == 0) continue;
		DC->monsters.emplace_back(Monster::create_monster(static_cast<MonsterType>(i), DC->level->get_road_path()));
		num_of_monsters[i]--;
		break;
	}
	monster_spawn_counter = LevelSetting::monster_spawn_rate;
	*/
}

void
Level::draw() {
	if(level == -1) return;
	for(auto &[i, j] : road_path) {
		int x1 = i * LevelSetting::grid_size[level];
		int y1 = j * LevelSetting::grid_size[level];
		int x2 = x1 + LevelSetting::grid_size[level];
		int y2 = y1 + LevelSetting::grid_size[level];
		al_draw_filled_rectangle(x1, y1, x2, y2, al_map_rgb(255, 244, 173));
	}

	// 畫出所有廚房工作台
	for (auto &st : stations) {
		st->draw();
	}
}

bool
Level::is_onroad(const Rectangle &region) {
	for(const Point &grid : road_path) {
		if(grid_to_region(grid).overlap(region))
			return true;
	}
	return false;
}

bool
Level::is_blocked(const Rectangle &region) const {
	for (const auto &st : stations) {
		if (st->shape && st->shape->overlap(region)) {
			return true;
		}
	}
	return false;
}

WorkStation*
Level::get_interactable_station(const Point &target_pos, float range) const {
	WorkStation* closest = nullptr;
	float best_dist = range;

	for (const auto &st : stations) {
		if (!st->shape) continue;
		float dx = st->shape->center_x() - target_pos.x;
		float dy = st->shape->center_y() - target_pos.y;
		float dist = std::sqrt(dx * dx + dy * dy);
		if (dist < best_dist) {
			best_dist = dist;
			closest = st.get();
		}
	}
	return closest;
}

Rectangle
Level::grid_to_region(const Point &grid) const {
	int x1 = grid.x * LevelSetting::grid_size[level];
	int y1 = grid.y * LevelSetting::grid_size[level];
	int x2 = x1 + LevelSetting::grid_size[level];
	int y2 = y1 + LevelSetting::grid_size[level];
	return Rectangle{x1, y1, x2, y2};
}