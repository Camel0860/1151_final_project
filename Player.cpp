#include "Player.h"
#include "shapes/Rectangle.h"
#include "data/DataCenter.h"
#include "Level.h"
#include "stations/WorkStation.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <algorithm>

// fixed settings
namespace PlayerSetting {
    constexpr int init_HP = 3;
    constexpr int init_coin = 100;
    constexpr int coin_freq = 60;
    constexpr int coin_increase = 5;
    constexpr float init_x = 300.0f;
    constexpr float init_y = 300.0f;
    constexpr float size = 40.0f;
    constexpr float interact_offset = 32.0f; // 互動偵測點離中心距離
    constexpr float stamina_drain = 1.8f;    // 衝刺每幀消耗體力
    constexpr float stamina_regen = 0.6f;    // 回復每幀體力
};

Player::Player()
    : HP(PlayerSetting::init_HP), coin(PlayerSetting::init_coin)
{
    this->coin_freq = PlayerSetting::coin_freq;
    this->coin_increase = PlayerSetting::coin_increase;
    coin_counter = PlayerSetting::coin_freq;

    // 建立廚師的 40x40 碰撞箱
    shape.reset(new Rectangle(
        PlayerSetting::init_x,
        PlayerSetting::init_y,
        PlayerSetting::init_x + PlayerSetting::size,
        PlayerSetting::init_y + PlayerSetting::size
    ));
}

FoodItem* Player::getHeldFood() const
{
    if (!isHolding(ItemType::FOOD)) return nullptr;
    return dynamic_cast<FoodItem*>(heldItem.get());
}

Plate* Player::getHeldPlate() const
{
    if (!isHolding(ItemType::PLATE)) return nullptr;
    return dynamic_cast<Plate*>(heldItem.get());
}

FireExtinguisher* Player::getHeldExtinguisher() const
{
    if (!isHolding(ItemType::EXTINGUISHER)) return nullptr;
    return dynamic_cast<FireExtinguisher*>(heldItem.get());
}

std::unique_ptr<FoodItem> Player::takeHeldFood()
{
    FoodItem* food = getHeldFood();
    if (!food) return nullptr;
    heldItem.release();
    return std::unique_ptr<FoodItem>(food);
}

std::unique_ptr<Plate> Player::takeHeldPlate()
{
    Plate* plate = getHeldPlate();
    if (!plate) return nullptr;
    heldItem.release();
    return std::unique_ptr<Plate>(plate);
}

Point Player::getInteractPoint() const
{
    if (!shape) return Point{0, 0};
    float cx = shape->center_x();
    float cy = shape->center_y();
    switch (facingDir) {
        case FacingDir::UP:    cy -= PlayerSetting::interact_offset; break;
        case FacingDir::DOWN:  cy += PlayerSetting::interact_offset; break;
        case FacingDir::LEFT:  cx -= PlayerSetting::interact_offset; break;
        case FacingDir::RIGHT: cx += PlayerSetting::interact_offset; break;
    }
    return Point{cx, cy};
}

void Player::update()
{
    // 暫時保留原本模板的金幣邏輯
    if (coin_counter) --coin_counter;
    else {
        coin += coin_increase;
        coin_counter = coin_freq;
    }

    if (!shape) return;

    ALLEGRO_KEYBOARD_STATE keyState;
    al_get_keyboard_state(&keyState);

    float dx = 0.0f;
    float dy = 0.0f;

    if (al_key_down(&keyState, ALLEGRO_KEY_W)) { dy -= 1.0f; facingDir = FacingDir::UP; }
    if (al_key_down(&keyState, ALLEGRO_KEY_S)) { dy += 1.0f; facingDir = FacingDir::DOWN; }
    if (al_key_down(&keyState, ALLEGRO_KEY_A)) { dx -= 1.0f; facingDir = FacingDir::LEFT; }
    if (al_key_down(&keyState, ALLEGRO_KEY_D)) { dx += 1.0f; facingDir = FacingDir::RIGHT; }

    // 衝刺判定（按住 Left Shift 且有體力）
    bool moving = (dx != 0.0f || dy != 0.0f);
    bool dashing = moving && (al_key_down(&keyState, ALLEGRO_KEY_LSHIFT) && stamina > 5.0f);

    float currentSpeed = dashing ? dashSpeed : speed;
    if (dashing) {
        stamina = std::max(0.0f, stamina - PlayerSetting::stamina_drain);
    } else {
        stamina = std::min(maxStamina, stamina + PlayerSetting::stamina_regen);
    }

    dx *= currentSpeed;
    dy *= currentSpeed;

    DataCenter* DC = DataCenter::get_instance();
    float half = PlayerSetting::size / 2.0f;
    float fieldSize = static_cast<float>(DC->game_field_length);

    // 輔助 lambda：檢查移動到 (nx, ny) 是否撞到工作台或超出邊界
    auto canMoveTo = [&](float nx, float ny) -> bool {
        if (nx - half < 0.0f || nx + half > fieldSize ||
            ny - half < 0.0f || ny + half > fieldSize) {
            return false;
        }
        Rectangle nextRegion{
            static_cast<int>(nx - half),
            static_cast<int>(ny - half),
            static_cast<int>(nx + half),
            static_cast<int>(ny + half)
        };
        if (DC->level && DC->level->is_blocked(nextRegion)) {
            return false;
        }
        return true;
    };

    // 分軸移動：X 軸與 Y 軸分開判定，撞牆時可沿著邊緣滑動
    if (dx != 0.0f && canMoveTo(shape->center_x() + dx, shape->center_y())) {
        shape->update_center_x(shape->center_x() + dx);
    }
    if (dy != 0.0f && canMoveTo(shape->center_x(), shape->center_y() + dy)) {
        shape->update_center_y(shape->center_y() + dy);
    }

    // 互動判定：按下 E 或 Space 時觸發面前工作台的 interact()，並記錄持續按住狀態
    bool interactPressed = al_key_down(&keyState, ALLEGRO_KEY_E) || al_key_down(&keyState, ALLEGRO_KEY_SPACE);
    if (!interactPressed) {
        suppressHoldUntilRelease = false;
    }

    if (interactPressed && !prevInteractPressed && DC->level) {
        Point target = getInteractPoint();
        WorkStation* station = DC->level->get_interactable_station(target, 45.0f);
        if (station) {
            Item* itemBefore = heldItem.get();
            station->interact(*this);
            // 若當次按鍵剛完成「放下／拿起」物品，需放開再按才會進入持續按住加工
            if (itemBefore != heldItem.get()) {
                suppressHoldUntilRelease = true;
            }
        }
    }

    interactHeld = interactPressed && !suppressHoldUntilRelease;
    prevInteractPressed = interactPressed;
}

void Player::draw()
{
    if (!shape) return;

    float cx = shape->center_x();
    float cy = shape->center_y();
    float half = PlayerSetting::size / 2.0f;

    // 廚師本體（暫用白色方塊 + 深灰外框代替貼圖）
    al_draw_filled_rectangle(cx - half, cy - half, cx + half, cy + half, al_map_rgb(245, 245, 245));
    al_draw_rectangle(cx - half, cy - half, cx + half, cy + half, al_map_rgb(60, 60, 60), 2.0f);

    // 畫一個紅色小點標示廚師目前面朝的方向
    float dotX = cx;
    float dotY = cy;
    switch (facingDir) {
        case FacingDir::UP:    dotY -= half - 6.0f; break;
        case FacingDir::DOWN:  dotY += half - 6.0f; break;
        case FacingDir::LEFT:  dotX -= half - 6.0f; break;
        case FacingDir::RIGHT: dotX += half - 6.0f; break;
    }
    al_draw_filled_circle(dotX, dotY, 4.0f, al_map_rgb(220, 70, 70));

    // 頭頂簡易體力條（有消耗時才顯示，保持畫面清爽）
    if (stamina < maxStamina) {
        float barW = 36.0f;
        float barH = 5.0f;
        float bx = cx - barW / 2.0f;
        float by = cy + half + 4.0f;
        al_draw_filled_rectangle(bx, by, bx + barW, by + barH, al_map_rgb(40, 40, 40));
        al_draw_filled_rectangle(bx, by, bx + barW * (stamina / maxStamina), by + barH, al_map_rgb(255, 210, 60));
    }

    // 多型繪製手持道具（食材、盤子或滅火器統一畫在廚師頭頂上方）
    if (heldItem) {
        heldItem->draw(static_cast<int>(cx), static_cast<int>(cy - 28.0f));
    }
}
