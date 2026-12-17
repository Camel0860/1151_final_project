#ifndef CUTTING_BOARD_H_INCLUDED
#define CUTTING_BOARD_H_INCLUDED

#include "WorkStation.h"

class CuttingBoard : public WorkStation {
public:
    CuttingBoard(float x, float y, float w, float h);
    void interact(Player& chef) override;
    void draw() override;

private:
    const float chopStep = 0.25f; // 每按一次互動增加 25% 進度（按 4 次切完）
};

#endif