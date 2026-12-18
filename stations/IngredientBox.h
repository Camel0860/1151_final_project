#ifndef INGREDIENT_BOX_H_INCLUDED
#define INGREDIENT_BOX_H_INCLUDED

#include "WorkStation.h"

class IngredientBox : public WorkStation {
public:
    IngredientBox(float x, float y, float w, float h, FoodType foodType);
    void interact(Player& chef) override;
    void draw() override;

private:
    FoodType foodType;
};

#endif