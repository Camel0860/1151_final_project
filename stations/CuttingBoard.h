#ifndef CUTTING_BOARD_H_INCLUDED
#define CUTTING_BOARD_H_INCLUDED

#include "WorkStation.h"

class CuttingBoard : public WorkStation {
public:
    CuttingBoard(float x, float y, float w, float h);
    void interact(Player& chef) override;
    void update() override;
    void draw() override;

private:
    void advanceChop(float delta);

    const float chopStep = 0.25f;              // 單次按鍵推進進度
    const float chopHoldRate = 1.0f / 90.0f;   // 長按互動鍵約 1.5 秒切完 (60 FPS)
};

#endif
