#include "FoodArea.h"
#include "../Core/Game.h"

FoodArea::FoodArea(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) :
    BudgetbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{}

void FoodArea::onClick()
{
}
