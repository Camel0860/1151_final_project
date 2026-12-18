#ifndef EXTINGUISHER_STAND_H_INCLUDED
#define EXTINGUISHER_STAND_H_INCLUDED

#include "WorkStation.h"

/**
 * @brief 廚房角落的滅火器置放架：空手可取用滅火器，手持滅火器可歸位。
 */
class ExtinguisherStand : public WorkStation {
public:
    ExtinguisherStand(float x, float y, float w, float h);
    void interact(Player& chef) override;
    void draw() override;
};

#endif
