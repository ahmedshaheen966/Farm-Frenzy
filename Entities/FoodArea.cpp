<<<<<<< HEAD
#include "FoodArea.h"
#include "../Core/Game.h"

FoodArea::FoodArea(Game* r_pGame, point r_point, int r_width, int r_height, string img_path, string ground_path) : Drawable(r_pGame, r_point, r_width, r_height)
{
	image_path = img_path;
	ground_image_path = ground_path;
	foodCount = 10;
}

// Task 17
void FoodArea::draw() const
{
    if (foodCount <= 0) return; 

    window* pWind = pGame->getWind();

    
    pWind->DrawImage(ground_image_path, RefPoint.x, RefPoint.y, width, height);

    
    int foodW = width / 2;
    int foodH = height / 2;
    int foodX = RefPoint.x + (width - foodW) / 2;
    int foodY = RefPoint.y + (height - foodH) / 2;
    pWind->DrawImage(image_path, foodX, foodY, foodW, foodH);

    
    pWind->SetPen(BLACK);
    pWind->SetFont(16, BOLD, BY_NAME, "Arial");
    pWind->DrawString(RefPoint.x + (width / 4), RefPoint.y + 5, "Food: " + to_string(foodCount));
}
=======
#include "FoodArea.h"
#include "../Core/Game.h"

FoodArea::FoodArea(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : Drawable(r_pGame, r_point, r_width, r_height)
{
	image_path = img_path;
	foodCount = 10;
}

void FoodArea::draw() const
{
	window* pWind = pGame->getWind();
	pWind->DrawImage(image_path, RefPoint.x, RefPoint.y, width, height);

	pWind->SetPen(BLACK);
	pWind->SetFont(16, BOLD, BY_NAME, "Arial");
	pWind->DrawString(RefPoint.x + 10, RefPoint.y - 20, "Food: " + to_string(foodCount));
}

int FoodArea::getFoodCount() const
{
	return foodCount;
}

void FoodArea::decreaseFood(int amount)
{
	foodCount -= amount;
	if (foodCount < 0) foodCount = 0;
}
>>>>>>> origin/main
