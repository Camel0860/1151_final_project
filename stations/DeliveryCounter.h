#ifndef DELIVERY_COUNTER_H_INCLUDED
#define DELIVERY_COUNTER_H_INCLUDED

#include "WorkStation.h"
#include "../items/Plate.h"
#include <vector>
#include <memory>

class DeliveryCounter : public WorkStation {
public:
    DeliveryCounter(float x, float y, float w, float h);
    void interact(Player& chef) override;
    void update() override;
    void draw() override;

    int getDeliveredCount() const { return deliveredCount; }

    // 綁定出餐口旁的工作檯，出餐後會自動將髒盤子退回該檯面供洗碗回收
    void setReturnCounter(WorkStation* counter) { returnCounter = counter; }

private:
    int deliveredCount = 0;
    WorkStation* returnCounter = nullptr;
    std::vector<std::unique_ptr<Plate>> dirtyPlates;
};

#endif
