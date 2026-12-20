#include "Rat.h"
#include "Level.h"
#include "stations/WorkStation.h"
#include "data/ImageCenter.h"
#include "data/FontCenter.h"
#include "shapes/Rectangle.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <queue>

namespace {
int clampGrid(float coord) {
    int g = static_cast<int>(coord / 40.0f);
    if (g < 0) return 0;
    if (g > 14) return 14;
    return g;
}

bool isCellWalkable(const Level& level, int gx, int gy) {
    if (gx < 0 || gx >= 15 || gy < 0 || gy >= 15) return false;
    Rectangle cell{gx * 40 + 4, gy * 40 + 4, gx * 40 + 36, gy * 40 + 36};
    return !level.is_blocked(cell);
}
} // namespace

Rat::Rat(float spawnX, float spawnY)
{
    shape.reset(new Rectangle(spawnX - 16.0f, spawnY - 16.0f, spawnX + 16.0f, spawnY + 16.0f));
}

void Rat::updateFacing(float dx, float dy)
{
    if (std::fabs(dx) > std::fabs(dy)) {
        dir = (dx >= 0.0f) ? RatDir::RIGHT : RatDir::LEFT;
    } else if (std::fabs(dy) > 0.01f) {
        dir = (dy >= 0.0f) ? RatDir::DOWN : RatDir::UP;
    }
}

WorkStation* Rat::findBestTarget(const Level& level) const
{
    if (!shape) return nullptr;
    float cx = shape->center_x();
    float cy = shape->center_y();

    WorkStation* best = nullptr;
    float bestDist = 1e9f;
    for (const auto& st : level.get_stations()) {
        if (!st || !st->shape || !st->hasStealableItem()) continue;
        float dx = st->shape->center_x() - cx;
        float dy = st->shape->center_y() - cy;
        float dist = std::sqrt(dx * dx + dy * dy);
        if (dist < bestDist) {
            bestDist = dist;
            best = st.get();
        }
    }
    return best;
}

bool Rat::buildGridBfsPath(const Level& level, int startGx, int startGy,
                           const std::vector<std::pair<int, int>>& goals)
{
    waypoints.clear();
    if (goals.empty()) return false;

    std::array<std::array<bool, gridDim>, gridDim> isGoal{};
    for (const auto& [gx, gy] : goals) {
        if (gx >= 0 && gx < gridDim && gy >= 0 && gy < gridDim) {
            isGoal[gy][gx] = true;
        }
    }

    std::array<std::array<bool, gridDim>, gridDim> visited{};
    std::array<std::array<std::pair<int, int>, gridDim>, gridDim> parent{};
    std::queue<std::pair<int, int>> q;

    visited[startGy][startGx] = true;
    parent[startGy][startGx] = {-1, -1};
    q.push({startGx, startGy});

    static constexpr int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    int foundX = -1, foundY = -1;

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        if (isGoal[y][x]) {
            foundX = x;
            foundY = y;
            break;
        }

        for (const auto& d : dirs) {
            int nx = x + d[0];
            int ny = y + d[1];
            if (nx < 0 || nx >= gridDim || ny < 0 || ny >= gridDim) continue;
            if (visited[ny][nx]) continue;
            if (!isCellWalkable(level, nx, ny)) continue;
            visited[ny][nx] = true;
            parent[ny][nx] = {x, y};
            q.push({nx, ny});
        }
    }

    if (foundX == -1) return false;

    std::vector<Point> rev;
    int cx = foundX, cy = foundY;
    while (cx != -1 && cy != -1) {
        rev.emplace_back(cx * tileSize + tileSize * 0.5f, cy * tileSize + tileSize * 0.5f);
        auto [px, py] = parent[cy][cx];
        cx = px;
        cy = py;
    }

    // 略過起點所在格（若有多格），保留依序前進的中繼點
    if (rev.size() > 1) rev.pop_back();
    std::reverse(rev.begin(), rev.end());
    waypoints = std::move(rev);
    return true;
}

bool Rat::planPathToStation(const Level& level, WorkStation* station)
{
    if (!shape || !station || !station->shape) return false;
    int sgx = clampGrid(station->shape->center_x());
    int sgy = clampGrid(station->shape->center_y());

    static constexpr int dirs[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    std::vector<std::pair<int, int>> adjGoals;
    for (const auto& d : dirs) {
        int nx = sgx + d[0];
        int ny = sgy + d[1];
        if (isCellWalkable(level, nx, ny)) {
            adjGoals.emplace_back(nx, ny);
        }
    }
    return buildGridBfsPath(level, clampGrid(shape->center_x()), clampGrid(shape->center_y()), adjGoals);
}

void Rat::planPatrolPath(const Level& level)
{
    if (!shape) return;
    // Level 2 走道巡邏點（上下中島周圍的空曠走道）
    static constexpr std::pair<int, int> patrolSpots[4] = {
        {3, 3}, {10, 3}, {10, 9}, {3, 9}
    };
    int pick = (animTick / 60) % 4;
    std::vector<std::pair<int, int>> goal = {patrolSpots[pick]};
    buildGridBfsPath(level, clampGrid(shape->center_x()), clampGrid(shape->center_y()), goal);
}

void Rat::planExitPath(const Level& level)
{
    if (!shape) return;
    std::vector<std::pair<int, int>> edgeGoals;
    for (int i = 0; i < gridDim; ++i) {
        if (isCellWalkable(level, i, 0))           edgeGoals.emplace_back(i, 0);
        if (isCellWalkable(level, i, gridDim - 1)) edgeGoals.emplace_back(i, gridDim - 1);
        if (isCellWalkable(level, 0, i))           edgeGoals.emplace_back(0, i);
        if (isCellWalkable(level, gridDim - 1, i)) edgeGoals.emplace_back(gridDim - 1, i);
    }

    buildGridBfsPath(level, clampGrid(shape->center_x()), clampGrid(shape->center_y()), edgeGoals);

    // 在邊界格之後補上一個場外目標點，讓老鼠平順走出畫面
    Point exitBase = waypoints.empty()
        ? Point{shape->center_x(), shape->center_y()}
        : waypoints.back();
    int gx = clampGrid(exitBase.x);
    int gy = clampGrid(exitBase.y);

    float outX = exitBase.x;
    float outY = exitBase.y;
    if (gx == 0)                outX = -32.0f;
    else if (gx == gridDim - 1) outX = 632.0f;
    else if (gy == 0)           outY = -32.0f;
    else                        outY = 632.0f;
    waypoints.emplace_back(outX, outY);
}

bool Rat::moveAlongWaypoints(float moveSpeed)
{
    if (!shape || waypoints.empty()) return true;

    Point next = waypoints.front();
    float cx = shape->center_x();
    float cy = shape->center_y();
    float dx = next.x - cx;
    float dy = next.y - cy;
    float dist = std::sqrt(dx * dx + dy * dy);

    if (dist <= moveSpeed) {
        shape->update_center_x(next.x);
        shape->update_center_y(next.y);
        updateFacing(dx, dy);
        waypoints.erase(waypoints.begin());
        return waypoints.empty();
    }

    float stepX = (dx / dist) * moveSpeed;
    float stepY = (dy / dist) * moveSpeed;
    shape->update_center_x(cx + stepX);
    shape->update_center_y(cy + stepY);
    updateFacing(stepX, stepY);
    return false;
}

bool Rat::scareAway(Level& level)
{
    if (!canBeScared() || !shape) return false;

    // 若老鼠正拖著偷來的物品，立刻將物品留在原地地板上供玩家撿回
    if (stolenItem) {
        float dropX = std::clamp(static_cast<float>(shape->center_x()), 24.0f, 576.0f);
        float dropY = std::clamp(static_cast<float>(shape->center_y()), 24.0f, 576.0f);
        level.drop_floor_item(std::move(stolenItem), Point{dropX, dropY});
    }

    state = RatState::FLEEING;
    targetStation = nullptr;
    warningFrames = 0;
    planExitPath(level);
    return true;
}

void Rat::update(Level& level)
{
    if (!shape || state == RatState::GONE) return;
    animTick++;

    switch (state) {
        case RatState::SEEKING: {
            if (retargetCooldown > 0) retargetCooldown--;

            // 檢查目前鎖定的目標是否仍然有可偷物品
            if (targetStation && !targetStation->hasStealableItem()) {
                targetStation = nullptr;
                waypoints.clear();
            }

            if (!targetStation && retargetCooldown == 0) {
                targetStation = findBestTarget(level);
                if (targetStation) {
                    if (!planPathToStation(level, targetStation)) {
                        targetStation = nullptr;
                    }
                } else if (waypoints.empty()) {
                    planPatrolPath(level);
                }
                retargetCooldown = 20;
            }

            bool arrived = moveAlongWaypoints(seekSpeed);
            if (targetStation && targetStation->shape) {
                float dx = targetStation->shape->center_x() - shape->center_x();
                float dy = targetStation->shape->center_y() - shape->center_y();
                if (arrived || std::sqrt(dx * dx + dy * dy) <= 46.0f) {
                    updateFacing(dx, dy);
                    state = RatState::WARNING;
                    warningFrames = 0;
                    waypoints.clear();
                }
            }
            break;
        }
        case RatState::WARNING: {
            // 目標被玩家搶先拿走了 -> 取消警示重新找目標
            if (!targetStation || !targetStation->hasStealableItem()) {
                targetStation = nullptr;
                warningFrames = 0;
                state = RatState::SEEKING;
                break;
            }

            warningFrames++;
            if (warningFrames >= warningDuration) {
                stolenItem = targetStation->stealItem();
                targetStation = nullptr;
                warningFrames = 0;
                if (stolenItem) {
                    state = RatState::DRAGGING;
                    planExitPath(level);
                } else {
                    state = RatState::SEEKING;
                }
            }
            break;
        }
        case RatState::DRAGGING: {
            moveAlongWaypoints(dragSpeed);
            float cx = shape->center_x();
            float cy = shape->center_y();
            if (cx < -20.0f || cx > 620.0f || cy < -20.0f || cy > 620.0f || waypoints.empty()) {
                // 拖出畫面邊界，物品消失並結束此老鼠生命週期
                stolenItem.reset();
                state = RatState::GONE;
            }
            break;
        }
        case RatState::FLEEING: {
            moveAlongWaypoints(fleeSpeed);
            float cx = shape->center_x();
            float cy = shape->center_y();
            if (cx < -20.0f || cx > 620.0f || cy < -20.0f || cy > 620.0f || waypoints.empty()) {
                state = RatState::GONE;
            }
            break;
        }
        case RatState::GONE:
            break;
    }
}

void Rat::draw()
{
    if (!shape || state == RatState::GONE) return;

    float cx = shape->center_x();
    float cy = shape->center_y();

    // 若正拖走物品，畫在老鼠身後一點的位置讓玩家一眼看出被拖走的東西
    if (state == RatState::DRAGGING && stolenItem) {
        float ox = 0.0f, oy = 0.0f;
        switch (dir) {
            case RatDir::UP:    oy = 16.0f;  break;
            case RatDir::DOWN:  oy = -16.0f; break;
            case RatDir::LEFT:  ox = 16.0f;  break;
            case RatDir::RIGHT: ox = -16.0f; break;
        }
        stolenItem->draw(static_cast<int>(cx + ox), static_cast<int>(cy + oy));
    }

    // 依移動方向繪製四方向老鼠貼圖
    const char* ratPath = "./assets/image/mouse/mouse_down.png";
    switch (dir) {
        case RatDir::UP:    ratPath = "./assets/image/mouse/mouse_up.png";    break;
        case RatDir::DOWN:  ratPath = "./assets/image/mouse/mouse_down.png";  break;
        case RatDir::LEFT:  ratPath = "./assets/image/mouse/mouse_left.png";  break;
        case RatDir::RIGHT: ratPath = "./assets/image/mouse/mouse_right.png"; break;
    }
    ALLEGRO_BITMAP* ratBmp = ImageCenter::get_instance()->get(ratPath);
    if (ratBmp) {
        constexpr float drawSize = 38.0f;
        al_draw_scaled_bitmap(
            ratBmp,
            0, 0,
            al_get_bitmap_width(ratBmp),
            al_get_bitmap_height(ratBmp),
            cx - drawSize / 2.0f,
            cy - drawSize / 2.0f,
            drawSize,
            drawSize,
            0
        );
    }

    // WARNING 或 DRAGGING 狀態：在老鼠頭頂顯示醒目紅色「!」驚嘆號警示
    if (state == RatState::WARNING || state == RatState::DRAGGING) {
        float pulse = ((animTick / 10) % 2 == 0) ? 1.0f : 0.0f;
        float badgeY = cy - 28.0f - pulse * 2.0f;
        if (badgeY < 14.0f) badgeY = cy + 28.0f;

        al_draw_filled_circle(cx, badgeY, 11.0f, al_map_rgb(225, 35, 35));
        al_draw_circle(cx, badgeY, 11.0f, al_map_rgb(255, 240, 200), 2.0f);
        ALLEGRO_FONT* font = FontCenter::get_instance()->caviar_dreams[FontSize::MEDIUM];
        if (font) {
            al_draw_text(font, al_map_rgb(255, 255, 255), cx, badgeY - 13.0f, ALLEGRO_ALIGN_CENTRE, "!");
        }

        // WARNING 期間補上紅色讀條，提醒玩家剩餘多久物品就會被拖走
        if (state == RatState::WARNING) {
            float barW = 34.0f;
            float barH = 5.0f;
            float bx = cx - barW / 2.0f;
            float by = badgeY + 13.0f;
            float ratio = std::min(1.0f, static_cast<float>(warningFrames) / warningDuration);
            al_draw_filled_rectangle(bx, by, bx + barW, by + barH, al_map_rgb(45, 20, 20));
            al_draw_filled_rectangle(bx, by, bx + barW * ratio, by + barH, al_map_rgb(245, 65, 50));
        }
    }
}
