#include "Level.h"
#include <string>
#include <cmath>
#include "Utils.h"
#include "monsters/Monster.h"
#include "data/DataCenter.h"
#include "data/ImageCenter.h"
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
	auto add_delivery_pair = [&](int dxGrid, int dyGrid, int rxGrid, int ryGrid) {
		auto delivery = make_unique<DeliveryCounter>(dxGrid * size, dyGrid * size, size, size);
		auto returnCounter = make_unique<WorkCounter>(rxGrid * size, ryGrid * size, size, size);
		delivery->setReturnCounter(returnCounter.get());
		stations.push_back(std::move(delivery));
		stations.push_back(std::move(returnCounter));
	};

	if (lvl == 1) {
		// ===== Level 1：開放式沙拉廚房（對應 Salad / Tomato Salad）=====
		// 上排：生菜箱、番茄箱、空白備料檯與垃圾桶
		stations.push_back(make_unique<IngredientBox>(3 * size, 2 * size, size, size, FoodType::LETTUCE));
		stations.push_back(make_unique<WorkCounter>(4 * size, 2 * size, size, size));
		stations.push_back(make_unique<IngredientBox>(5 * size, 2 * size, size, size, FoodType::TOMATO));
		stations.push_back(make_unique<WorkCounter>(7 * size, 2 * size, size, size));
		stations.push_back(make_unique<WorkCounter>(8 * size, 2 * size, size, size));
		stations.push_back(make_unique<TrashCan>(10 * size, 2 * size, size, size));

		// 左排：3 張切菜板與備料檯
		stations.push_back(make_unique<CuttingBoard>(2 * size, 4 * size, size, size));
		stations.push_back(make_unique<CuttingBoard>(2 * size, 5 * size, size, size));
		stations.push_back(make_unique<CuttingBoard>(2 * size, 6 * size, size, size));
		stations.push_back(make_unique<WorkCounter>(2 * size, 8 * size, size, size));

		// 右排：3 個初始乾淨盤子與洗碗槽
		stations.push_back(make_unique<WorkCounter>(11 * size, 4 * size, size, size, make_unique<Plate>()));
		stations.push_back(make_unique<WorkCounter>(11 * size, 5 * size, size, size, make_unique<Plate>()));
		stations.push_back(make_unique<WorkCounter>(11 * size, 6 * size, size, size, make_unique<Plate>()));
		stations.push_back(make_unique<Sink>(11 * size, 8 * size, size, size));

		// 下排：出餐口與髒盤回收工作檯
		stations.push_back(make_unique<WorkCounter>(5 * size, 11 * size, size, size));
		add_delivery_pair(6, 11, 7, 11);
		stations.push_back(make_unique<WorkCounter>(8 * size, 11 * size, size, size));
	}
	else {
		// ===== Level 2：中島分隔雙動線漢堡廚房（對應 Tomato Salad / Cheese Burger / Classic Burger）=====
		// 上排：全 5 種食材箱、備料檯與右上角滅火器架
		stations.push_back(make_unique<IngredientBox>(2 * size, 1 * size, size, size, FoodType::LETTUCE));
		stations.push_back(make_unique<IngredientBox>(3 * size, 1 * size, size, size, FoodType::TOMATO));
		stations.push_back(make_unique<IngredientBox>(4 * size, 1 * size, size, size, FoodType::CHEESE));
		stations.push_back(make_unique<IngredientBox>(5 * size, 1 * size, size, size, FoodType::BREAD));
		stations.push_back(make_unique<IngredientBox>(6 * size, 1 * size, size, size, FoodType::MEAT));
		stations.push_back(make_unique<WorkCounter>(8 * size, 1 * size, size, size));
		stations.push_back(make_unique<ExtinguisherStand>(11 * size, 1 * size, size, size));

		// 左排：冷盤切菜區與垃圾桶
		stations.push_back(make_unique<CuttingBoard>(1 * size, 4 * size, size, size));
		stations.push_back(make_unique<CuttingBoard>(1 * size, 5 * size, size, size));
		stations.push_back(make_unique<CuttingBoard>(1 * size, 6 * size, size, size));
		stations.push_back(make_unique<TrashCan>(1 * size, 9 * size, size, size));

		// 中央中島（地形動線障礙＋漢堡組裝區，擺放 3 個初始乾淨盤子；避開玩家出生點 (7.5, 7.5)）
		stations.push_back(make_unique<WorkCounter>(5 * size, 5 * size, size, size, make_unique<Plate>()));
		stations.push_back(make_unique<WorkCounter>(6 * size, 5 * size, size, size, make_unique<Plate>()));
		stations.push_back(make_unique<WorkCounter>(7 * size, 5 * size, size, size, make_unique<Plate>()));
		stations.push_back(make_unique<WorkCounter>(8 * size, 5 * size, size, size));

		// 右排：3 座熱食爐具、洗碗槽與暫放檯
		stations.push_back(make_unique<Stove>(12 * size, 3 * size, size, size));
		stations.push_back(make_unique<Stove>(12 * size, 4 * size, size, size));
		stations.push_back(make_unique<Stove>(12 * size, 5 * size, size, size));
		stations.push_back(make_unique<Sink>(12 * size, 8 * size, size, size));
		stations.push_back(make_unique<WorkCounter>(12 * size, 9 * size, size, size));

		// 下排：出餐口與髒盤回收工作檯
		stations.push_back(make_unique<WorkCounter>(5 * size, 12 * size, size, size));
		add_delivery_pair(6, 12, 7, 12);
		stations.push_back(make_unique<WorkCounter>(8 * size, 12 * size, size, size));
	}
}

void
Level::update() {
	// 更新所有廚房工作台（例如爐具烹煮/燒焦/滅火計時、切菜、洗碗）
	for (auto &st : stations) {
		st->update();
	}
}

void
Level::draw() {
	if(level == -1) return;

	// 以 ground.png 平鋪繪製廚房地板
	ALLEGRO_BITMAP* groundBmp = ImageCenter::get_instance()->get("./assets/image/kitchen/ground.png");
	if (groundBmp) {
		float tileSize = static_cast<float>(LevelSetting::grid_size[level]);
		int srcW = al_get_bitmap_width(groundBmp);
		int srcH = al_get_bitmap_height(groundBmp);
		for (int gy = 0; gy < grid_h; ++gy) {
			for (int gx = 0; gx < grid_w; ++gx) {
				al_draw_scaled_bitmap(
					groundBmp,
					0, 0, srcW, srcH,
					gx * tileSize, gy * tileSize,
					tileSize, tileSize,
					0
				);
			}
		}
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