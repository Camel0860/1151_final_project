#ifndef RAT_H_INCLUDED
#define RAT_H_INCLUDED

#include "Object.h"
#include "items/Item.h"
#include "shapes/Point.h"
#include <memory>
#include <vector>

class Level;
class WorkStation;

enum class RatState {
    SEEKING,   // 尋找並走向有可偷物品的工作台（無目標時在走道巡邏）
    WARNING,   // 抵達目標旁：顯示紅色「!」警示，倒數後下手偷取
    DRAGGING,  // 已偷走物品：慢速往畫面邊緣拖走
    FLEEING,   // 被玩家按 E 趕跑：快速逃離畫面
    GONE       // 已離開畫面，等待 Level 移除
};

enum class RatDir {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

/**
 * @brief Level 2 廚房干擾單位：偷吃／拖走桌上盤子與已處理食材的老鼠（繼承 Object）
 */
class Rat : public Object {
public:
    Rat(float spawnX, float spawnY);
    ~Rat() override = default;

    void update(Level& level);
    void draw() override;

    // 玩家在 WARNING 或 DRAGGING 狀態靠近按 E 趕跑老鼠；若正拖著物品則將其留在原地地板
    bool canBeScared() const { return state == RatState::WARNING || state == RatState::DRAGGING; }
    bool scareAway(Level& level);

    RatState getState() const { return state; }
    bool isGone() const { return state == RatState::GONE; }

private:
    WorkStation* findBestTarget(const Level& level) const;
    bool planPathToStation(const Level& level, WorkStation* station);
    void planPatrolPath(const Level& level);
    void planExitPath(const Level& level);
    bool buildGridBfsPath(const Level& level, int startGx, int startGy,
                          const std::vector<std::pair<int, int>>& goals);
    bool moveAlongWaypoints(float moveSpeed);
    void updateFacing(float dx, float dy);

private:
    RatState state = RatState::SEEKING;
    RatDir dir = RatDir::DOWN;
    WorkStation* targetStation = nullptr;
    std::unique_ptr<Item> stolenItem;
    std::vector<Point> waypoints;

    int warningFrames = 0;
    int animTick = 0;
    int retargetCooldown = 0;

    static constexpr int gridDim = 15;
    static constexpr float tileSize = 40.0f;
    static constexpr int warningDuration = 150; // 2.5 秒警示（60 FPS）
    static constexpr float seekSpeed = 1.9f;
    static constexpr float dragSpeed = 1.15f;
    static constexpr float fleeSpeed = 4.2f;
};

#endif
