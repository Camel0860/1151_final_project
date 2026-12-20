#ifndef LEVEL_H_INCLUDED
#define LEVEL_H_INCLUDED

#include <vector>
#include <utility>
#include <tuple>
#include <memory>
#include "./shapes/Point.h"
#include "./shapes/Rectangle.h"
#include "./stations/WorkStation.h"
#include "./items/Item.h"
#include "Rat.h"

class Player;

class Level
{
public:
	Level() {}
	void init();
	void load_level(int lvl);
	void update();
	void draw();
	bool is_onroad(const Rectangle &region);
	Rectangle grid_to_region(const Point &grid) const;
	const std::vector<Point> &get_road_path() const
	{ return road_path; }
	int remain_monsters() const {
		int res = 0;
		for(const int &i : num_of_monsters) res += i;
		return res;
	}

	// ===== 廚房設備與物理整合 =====
	void init_kitchen(int lvl);
	bool is_blocked(const Rectangle &region) const;
	WorkStation* get_interactable_station(const Point &target_pos, float range = 45.0f) const;
	void drop_floor_item(std::unique_ptr<Item> item, const Point &pos);
	bool interact_floor_item(Player& chef, const Point &target_pos, float range = 45.0f, bool allowDrop = true);
	bool try_scare_rat(Player& chef, const Point &target_pos, float range = 60.0f);
	const std::vector<std::unique_ptr<WorkStation>>& get_stations() const { return stations; }

private:
	struct FloorItem {
		std::unique_ptr<Item> item;
		Point pos;
	};

	std::vector<Point> road_path;
	int level;
	int grid_w;
	int grid_h;
	int monster_spawn_counter;
	std::vector<int> num_of_monsters;

	// 存放目前關卡的所有廚房工作台
	std::vector<std::unique_ptr<WorkStation>> stations;

	// 直接擺放在地板上的道具（例如滅火器，以及被趕跑的老鼠留在原地的盤子／食材）
	std::vector<FloorItem> floorItems;

	// Level 2 偷吃／拖走食材的老鼠干擾單位
	std::vector<std::unique_ptr<Rat>> rats;
	int ratElapsedFrames = 0;
	int ratsSpawned = 0;
};

#endif