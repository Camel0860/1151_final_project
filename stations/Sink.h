#ifndef SINK_H_INCLUDED
#define SINK_H_INCLUDED

#include "WorkStation.h"
#include "../items/Plate.h"
#include <memory>

class Sink : public WorkStation {
public:
    Sink(float x, float y, float w, float h);
    ~Sink() override = default;

    void interact(Player& chef) override;
    void update() override;
    void draw() override;

    // 放入髒盤子
    bool putDirtyPlate(std::unique_ptr<Plate> plate);
    // 推進清洗進度
    void washStep(float dt = 1.0f / 60.0f);

private:
    float washDuration; // 清洗所需秒數
};

#endif
