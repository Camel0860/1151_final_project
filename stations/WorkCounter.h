#ifndef WORK_COUNTER_H_INCLUDED
#define WORK_COUNTER_H_INCLUDED

#include "WorkStation.h"

/**
 * @brief 空白工作檯：可暫放任何道具（食材、盤子、滅火器），並支援直接在桌上組裝裝盤。
 */
class WorkCounter : public WorkStation {
public:
    WorkCounter(float x, float y, float w, float h, std::unique_ptr<Item> initialItem = nullptr);
    void interact(Player& chef) override;
    void draw() override;
};

#endif
