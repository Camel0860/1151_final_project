#ifndef SINK_H_INCLUDED
#define SINK_H_INCLUDED

#include "WorkStation.h"
#include "../items/Plate.h"

class Sink : public WorkStation {
public:
    Sink(float x, float y, float w, float h);
    ~Sink() override;

    void interact(Player& chef) override;
    void update() override;
    void draw() override;

    // 放入髒盤子
    bool putDirtyPlate(Plate* plate);
    // 開始/持續清洗（可綁定互動鍵）
    void washStep(float dt = 1.0f / 60.0f);

private:
    Plate* currentPlate;
    float washProgress;      // 0.0 ~ 1.0
    float washDuration;      // 清洗所需秒數
};

#endif