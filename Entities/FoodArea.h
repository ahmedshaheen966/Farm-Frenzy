// Phase 1 - Task 5

#pragma once

#include "../Core/Drawable.h"
#include <string>

using namespace std;

class FoodArea : public Drawable
{
private:
    string image_path;

public:
    FoodArea(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);

    virtual void draw() const override;
};