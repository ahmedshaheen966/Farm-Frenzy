// Phase 1 - Task 5

#include "FoodArea.h"
#include "../Core/Game.h"

FoodArea::FoodArea(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : Drawable(r_pGame, r_point, r_width, r_height)
{
    image_path = img_path;
}

void FoodArea::draw() const
{
    window* pWind = pGame->getWind();

    pWind->DrawImage(image_path, RefPoint.x, RefPoint.y, width, height);
}