#ifndef FIRE_EXTINGUISHER_H_INCLUDED
#define FIRE_EXTINGUISHER_H_INCLUDED

#include "Item.h"

class FireExtinguisher : public Item {
public:
    FireExtinguisher() = default;
    ~FireExtinguisher() override = default;

    using Item::draw;
    void draw(int cx, int cy) const override;
    ItemType getItemType() const override { return ItemType::EXTINGUISHER; }
};

#endif
