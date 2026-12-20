#include "Level.h"
#include <string>
#include <cmath>
#include "Utils.h"
#include "monsters/Monster.h"
#include "data/DataCenter.h"
#include "data/ImageCenter.h"
#include "data/FontCenter.h"
#include "Player.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include "shapes/Point.h"
#include "shapes/Rectangle.h"
#include <array>
#include <algorithm>

// 引入所有工作台子類別與初始盤子
#include "stations/IngredientBox.h"
#include "stations/CuttingBoard.h"
#include "stations/Stove.h"
#include "stations/TrashCan.h"
#include "stations/DeliveryCounter.h"
#include "stations/Sink.h"
#include "stations/WorkCounter.h"
#include "items/Plate.h"
#include "items/FireExtinguisher.h"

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
	floorItems.clear();
	rats.clear();
	ratElapsedFrames = 0;
	ratsSpawned = 0;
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
	floorItems.clear();
	rats.clear();
	ratElapsedFrames = 0;
	ratsSpawned = 0;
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
		// 上排：全 5 種食材箱與備料檯（滅火器直接放於右上角地板）
		stations.push_back(make_unique<IngredientBox>(2 * size, 1 * size, size, size, FoodType::LETTUCE));
		stations.push_back(make_unique<IngredientBox>(3 * size, 1 * size, size, size, FoodType::TOMATO));
		stations.push_back(make_unique<IngredientBox>(4 * size, 1 * size, size, size, FoodType::CHEESE));
		stations.push_back(make_unique<IngredientBox>(5 * size, 1 * size, size, size, FoodType::BREAD));
		stations.push_back(make_unique<IngredientBox>(6 * size, 1 * size, size, size, FoodType::MEAT));
		stations.push_back(make_unique<WorkCounter>(8 * size, 1 * size, size, size));

		drop_floor_item(
			make_unique<FireExtinguisher>(),
			Point{11.0f * size + size / 2.0f, 1.0f * size + size / 2.0f}
		);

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

	// Level 2 老鼠干擾排程：開局約 60 秒出現第 1 隻，後續於 95 秒、125 秒各再出 1 隻
	if (level >= 2) {
		ratElapsedFrames++;
		static constexpr int spawnFrames[3] = {60 * 60, 95 * 60, 125 * 60};
		static constexpr float spawnPos[3][2] = {
			{20.0f, 140.0f},  // 左側走道
			{580.0f, 420.0f}, // 右下走道
			{580.0f, 100.0f}  // 右上走道
		};
		if (ratsSpawned < 3 && ratElapsedFrames >= spawnFrames[ratsSpawned]) {
			rats.push_back(make_unique<Rat>(spawnPos[ratsSpawned][0], spawnPos[ratsSpawned][1]));
			ratsSpawned++;
		}
	}

	// 更新所有老鼠並移除已逃離畫面的個體
	for (auto &r : rats) {
		r->update(*this);
	}
	rats.erase(
		std::remove_if(rats.begin(), rats.end(), [](const unique_ptr<Rat>& r) {
			return !r || r->isGone();
		}),
		rats.end()
	);
}

void
Level::draw() {
	if(level == -1) return;

	// 以 ground.png 平鋪繪製廚房地板
	ALLEGRO_BITMAP* groundBmp = ImageCenter::get_instance()->get("./assets/image/kitchen/ground.png");
	if (groundBmp) {
		float tileSize = 240.0f;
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

	// 畫出直接擺放在地板上的道具（滅火器、或被趕跑老鼠留在原地的盤子／食材）
	for (const auto &fi : floorItems) {
		if (fi.item) {
			fi.item->draw(static_cast<int>(fi.pos.x), static_cast<int>(fi.pos.y));
		}
	}

	// 畫出所有廚房工作台
	for (auto &st : stations) {
		st->draw();
	}

	// 畫出所有干擾老鼠與其紅色驚嘆號警示
	for (auto &r : rats) {
		r->draw();
	}

	// 輔助 lambda：繪製可開關的 [E] 提示標籤
	auto drawHintBadge = [](float cx, float badgeY) {
		al_draw_filled_rounded_rectangle(
			cx - 14.0f, badgeY - 9.0f,
			cx + 14.0f, badgeY + 9.0f,
			4.0f, 4.0f,
			al_map_rgba(35, 25, 20, 220)
		);
		al_draw_rounded_rectangle(
			cx - 14.0f, badgeY - 9.0f,
			cx + 14.0f, badgeY + 9.0f,
			4.0f, 4.0f,
			al_map_rgb(255, 230, 110),
			1.5f
		);
		ALLEGRO_FONT* hintFont = FontCenter::get_instance()->caviar_dreams[FontSize::SMALL];
		if (hintFont) {
			al_draw_text(
				hintFont,
				al_map_rgb(255, 240, 140),
				cx, badgeY - 7.0f,
				ALLEGRO_ALIGN_CENTRE,
				"[E]"
			);
		}
	};

	// 畫出玩家面前可互動目標（優先顯示可趕跑的老鼠，其次工作台，再其次地板道具）
	DataCenter *DC = DataCenter::get_instance();
	if (DC && DC->player && DC->player->shape) {
		Point interactPt = DC->player->getInteractPoint();
		float px = DC->player->shape->center_x();
		float py = DC->player->shape->center_y();

		// 1. 檢查附近是否有可按 E 趕跑的老鼠（WARNING / DRAGGING）
		Rat* nearbyRat = nullptr;
		float bestRatDist = 60.0f;
		for (auto &r : rats) {
			if (!r || !r->shape || !r->canBeScared()) continue;
			float rx = r->shape->center_x();
			float ry = r->shape->center_y();
			float d1 = std::sqrt((rx - interactPt.x) * (rx - interactPt.x) + (ry - interactPt.y) * (ry - interactPt.y));
			float d2 = std::sqrt((rx - px) * (rx - px) + (ry - py) * (ry - py));
			float d = std::min(d1, d2);
			if (d < bestRatDist) {
				bestRatDist = d;
				nearbyRat = r.get();
			}
		}

		if (nearbyRat && nearbyRat->shape) {
			float rx = nearbyRat->shape->center_x();
			float ry = nearbyRat->shape->center_y();
			al_draw_circle(rx, ry, 21.0f, al_map_rgb(255, 235, 90), 2.5f);
			if (DC->show_interact_hint) {
				float badgeY = ry + 26.0f;
				if (badgeY > 585.0f) badgeY = ry - 44.0f;
				drawHintBadge(rx, badgeY);
			}
		}
		else {
			WorkStation* target = get_interactable_station(interactPt, 45.0f);
			if (target && target->shape) {
				float cx = target->shape->center_x();
				float cy = target->shape->center_y();
				al_draw_rectangle(cx - 21, cy - 21, cx + 21, cy + 21, al_map_rgb(255, 235, 90), 2.5f);

				if (DC->show_interact_hint) {
					float badgeY = (target->getProgress() > 0.0f) ? (cy - 46.0f) : (cy - 30.0f);
					if (badgeY < 12.0f) badgeY = cy + 28.0f;
					drawHintBadge(cx, badgeY);
				}
			}
			else if (!DC->player->hasItem()) {
				const FloorItem* nearFloor = nullptr;
				float bestFloorDist = 45.0f;
				for (const auto &fi : floorItems) {
					if (!fi.item) continue;
					float d1 = std::sqrt((fi.pos.x - interactPt.x) * (fi.pos.x - interactPt.x) + (fi.pos.y - interactPt.y) * (fi.pos.y - interactPt.y));
					float d2 = std::sqrt((fi.pos.x - px) * (fi.pos.x - px) + (fi.pos.y - py) * (fi.pos.y - py));
					float d = std::min(d1, d2);
					if (d < bestFloorDist) {
						bestFloorDist = d;
						nearFloor = &fi;
					}
				}
				if (nearFloor) {
					al_draw_circle(nearFloor->pos.x, nearFloor->pos.y, 19.0f, al_map_rgb(255, 235, 90), 2.5f);
					if (DC->show_interact_hint) {
						float badgeY = nearFloor->pos.y - 28.0f;
						if (badgeY < 12.0f) badgeY = nearFloor->pos.y + 26.0f;
						drawHintBadge(nearFloor->pos.x, badgeY);
					}
				}
			}
		}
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

void
Level::drop_floor_item(std::unique_ptr<Item> item, const Point &pos) {
	if (!item) return;
	floorItems.push_back(FloorItem{std::move(item), pos});
}

bool
Level::try_scare_rat(Player& chef, const Point &target_pos, float range) {
	Rat* closest = nullptr;
	float bestDist = range;
	float px = chef.shape ? static_cast<float>(chef.shape->center_x()) : target_pos.x;
	float py = chef.shape ? static_cast<float>(chef.shape->center_y()) : target_pos.y;

	for (auto &r : rats) {
		if (!r || !r->shape || !r->canBeScared()) continue;
		float rx = r->shape->center_x();
		float ry = r->shape->center_y();
		float d1 = std::sqrt((rx - target_pos.x) * (rx - target_pos.x) + (ry - target_pos.y) * (ry - target_pos.y));
		float d2 = std::sqrt((rx - px) * (rx - px) + (ry - py) * (ry - py));
		float d = std::min(d1, d2);
		if (d < bestDist) {
			bestDist = d;
			closest = r.get();
		}
	}
	if (closest) {
		return closest->scareAway(*this);
	}
	return false;
}

bool
Level::interact_floor_item(Player& chef, const Point &target_pos, float range, bool allowDrop) {
	// 情況 1：玩家空手 -> 撿起最近的地表物品（滅火器或老鼠被趕跑留下的盤子／食材）
	if (!chef.hasItem() && !floorItems.empty()) {
		size_t bestIdx = floorItems.size();
		float bestDist = range;
		float px = chef.shape ? static_cast<float>(chef.shape->center_x()) : target_pos.x;
		float py = chef.shape ? static_cast<float>(chef.shape->center_y()) : target_pos.y;

		for (size_t i = 0; i < floorItems.size(); ++i) {
			if (!floorItems[i].item) continue;
			float fx = floorItems[i].pos.x;
			float fy = floorItems[i].pos.y;
			float d1 = std::sqrt((fx - target_pos.x) * (fx - target_pos.x) + (fy - target_pos.y) * (fy - target_pos.y));
			float d2 = std::sqrt((fx - px) * (fx - px) + (fy - py) * (fy - py));
			float d = std::min(d1, d2);
			if (d < bestDist) {
				bestDist = d;
				bestIdx = i;
			}
		}
		if (bestIdx < floorItems.size()) {
			chef.giveItem(std::move(floorItems[bestIdx].item));
			floorItems.erase(floorItems.begin() + static_cast<ptrdiff_t>(bestIdx));
			return true;
		}
		return false;
	}

	// 情況 2：玩家手持滅火器且面前是空地 -> 放回地上
	if (allowDrop && chef.isHolding(ItemType::EXTINGUISHER)) {
		DataCenter *DC = DataCenter::get_instance();
		float fieldSize = DC ? static_cast<float>(DC->game_field_length) : 600.0f;
		float dropX = target_pos.x;
		float dropY = target_pos.y;
		if (dropX < 20.0f || dropX > fieldSize - 20.0f || dropY < 20.0f || dropY > fieldSize - 20.0f) {
			if (chef.shape) {
				dropX = chef.shape->center_x();
				dropY = chef.shape->center_y();
			}
		}
		drop_floor_item(chef.takeItem(), Point{dropX, dropY});
		return true;
	}
	return false;
}

Rectangle
Level::grid_to_region(const Point &grid) const {
	int x1 = grid.x * LevelSetting::grid_size[level];
	int y1 = grid.y * LevelSetting::grid_size[level];
	int x2 = x1 + LevelSetting::grid_size[level];
	int y2 = y1 + LevelSetting::grid_size[level];
	return Rectangle{x1, y1, x2, y2};
}