#ifndef LEVEL_H_INCLUDED
#define LEVEL_H_INCLUDED

#include <vector>
#include <utility>
#include <tuple>
#include <memory>
#include "./shapes/Rectangle.h"
#include "./stations/WorkStation.h"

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
	const std::vector<std::unique_ptr<WorkStation>>& get_stations() const { return stations; }

private:
	std::vector<Point> road_path;
	int level;
	int grid_w;
	int grid_h;
	int monster_spawn_counter;
	std::vector<int> num_of_monsters;

	// 存放目前關卡的所有廚房工作台
	std::vector<std::unique_ptr<WorkStation>> stations;
};

#endif