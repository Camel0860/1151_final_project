#ifndef TRASH_CAN_H_INCLUDED
#define TRASH_CAN_H_INCLUDED

#include "WorkStation.h"

class TrashCan : public WorkStation {
public:
    TrashCan(float x, float y, float w, float h);
    void interact(Player& chef) override;
    void draw() override;
};

#endif