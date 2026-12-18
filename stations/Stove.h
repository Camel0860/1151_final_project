#ifndef STOVE_H_INCLUDED
#define STOVE_H_INCLUDED

#include "WorkStation.h"

class Stove : public WorkStation {
public:
    Stove(float x, float y, float w, float h);
    void interact(Player& chef) override;
    void update() override;
    void draw() override;

    // 預留給 UI 警示或滅火器判斷用
    bool isBurnt() const;
    bool getIsOnFire() const { return isOnFire; }
    void extinguish() { isOnFire = false; }

private:
    bool isOnFire = false;
    int cookFrames = 0;

    // 假設主迴圈為 60 FPS
    const int timeToCook = 300;   // 5 秒煮熟
    const int timeToBurn = 600;   // 熟後再放 5 秒（總計 10 秒）燒焦
    const int timeToFire = 780;   // 燒焦後再放 3 秒（總計 13 秒）起火
};

#endif