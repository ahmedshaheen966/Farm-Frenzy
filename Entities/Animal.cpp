#include "Animal.h"
#include "../Config/GameConfig.h"
#include "../Core/Game.h"
#include <iostream>
using namespace std;

Animal::Animal(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : Drawable(r_pGame, r_point, r_width, r_height)
{
	image_path = img_path;
	curr_pos = r_point;
	curr_vel.x = 2;
	curr_vel.y = 2;
}

void Animal::draw() const
{
	window* pWind = pGame->getWind();
	pWind->DrawImage(image_path, RefPoint.x, RefPoint.y, width, height);
}

void Animal::handleBoundaryCollision()
{
	int minX = 10;
	int maxX = config.windWidth - width - 10;
	int minY = (2 * config.toolBarHeight) + 10;
	int maxY = config.windHeight - config.statusBarHeight - height - 10;

	if (curr_pos.x <= minX)
	{
		curr_pos.x = minX;
		curr_vel.x = -curr_vel.x;
	}
	else if (curr_pos.x >= maxX)
	{
		curr_pos.x = maxX;
		curr_vel.x = -curr_vel.x;
	}

	if (curr_pos.y <= minY)
	{
		curr_pos.y = minY;
		curr_vel.y = -curr_vel.y;
	}
	else if (curr_pos.y >= maxY)
	{
		curr_pos.y = maxY;
		curr_vel.y = -curr_vel.y;
	}
}

void Animal::moveStep()
{
	curr_pos.x += curr_vel.x;
	curr_pos.y += curr_vel.y;
	handleBoundaryCollision();
	RefPoint = curr_pos;
}

bool Animal::checkCollision(point otherPos, int otherW, int otherH) const
{
	return !(curr_pos.x + width < otherPos.x ||
		curr_pos.x > otherPos.x + otherW ||
		curr_pos.y + height < otherPos.y ||
		curr_pos.y > otherPos.y + otherH);
}

void Animal::increaseFoodCount(int amount)
{
	eatenFoodCount += amount;
}

int Animal::getEatenFoodCount() const
{
	return eatenFoodCount;
}

<<<<<<< HEAD
// Task 14
void Animal::moveTowardFood(point foodPos)
{
	int dx = foodPos.x - curr_pos.x;
	int dy = foodPos.y - curr_pos.y;

	if (dx != 0) curr_vel.x = (dx > 0 ? 2 : -2) + (rand() % 3 - 1);
	if (dy != 0) curr_vel.y = (dy > 0 ? 2 : -2) + (rand() % 3 - 1);

	curr_pos.x += curr_vel.x;
	curr_pos.y += curr_vel.y;
	handleBoundaryCollision();
	RefPoint = curr_pos;
}

=======
>>>>>>> origin/main
Chick::Chick(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : Animal(r_pGame, r_point, r_width, r_height, img_path)
{
}

void Chick::moveStep()
{
	Animal::moveStep();
}

Cow::Cow(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : Animal(r_pGame, r_point, r_width, r_height, img_path)
{
	isSick = false;
}

void Cow::setSick(bool state)
{
	isSick = state;
}

void Cow::moveStep()
{
	Animal::moveStep();
}

void Cow::draw() const
{
	window* pWind = pGame->getWind();
	if (isSick)
<<<<<<< HEAD
		pWind->DrawImage("images\\COW_SICK.jpg", RefPoint.x, RefPoint.y, width, height); //Task 37
=======
		pWind->DrawImage("images\\COW_SICK.jpg", RefPoint.x, RefPoint.y, width, height);
>>>>>>> origin/main
	else
		pWind->DrawImage(image_path, RefPoint.x, RefPoint.y, width, height);
}

Wolf::Wolf(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : Animal(r_pGame, r_point, r_width, r_height, img_path)
{
}

<<<<<<< HEAD
// Task 16
void Wolf::moveStep()
{
	if (rand() % 10 < 3)
	{
		curr_vel.x = (rand() % 7 - 3);
		curr_vel.y = (rand() % 7 - 3);
	}
	curr_pos.x += curr_vel.x;
	curr_pos.y += curr_vel.y;
	handleBoundaryCollision();
	RefPoint = curr_pos;
}
=======
void Wolf::moveStep()
{
	Animal::moveStep();
}
>>>>>>> origin/main
