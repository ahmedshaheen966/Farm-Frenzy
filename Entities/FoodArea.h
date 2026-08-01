#pragma once
#include "../UI/BudgetBar.h"   // بدل ../Core/Drawable.h
#include <string>
using namespace std;

class FoodArea : public BudgetbarIcon
{
public:
    FoodArea(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
    void onClick() override;
};
