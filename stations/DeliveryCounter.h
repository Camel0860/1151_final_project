#ifndef DELIVERY_COUNTER_H_INCLUDED
#define DELIVERY_COUNTER_H_INCLUDED

#include "WorkStation.h"

class DeliveryCounter : public WorkStation {
public:
    DeliveryCounter(float x, float y, float w, float h);
    void interact(Player& chef) override;
    void draw() override;

    int getDeliveredCount() const { return deliveredCount; }

private:
    int deliveredCount = 0;
};

#endif