#include "Animal.h"
#include "../Config/GameConfig.h"
#include "../Core/Game.h"
#include <iostream>
using namespace std;

Animal::Animal(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : Drawable(r_pGame, r_point, r_width, r_height)
{
	image_path = img_path;
	curr_pos = r_point;
	curr_vel.x = 1;
	curr_vel.y = 1;

}

void Animal::draw() const
{
	//draw image of this object
	window* pWind = pGame->getWind();
	pWind->DrawImage(image_path, RefPoint.x, RefPoint.y, width, height);
}

Chick::Chick(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : Animal(r_pGame, r_point, r_width, r_height, img_path)
{}

void Chick::moveStep()
{
	//TO DO: add code for cleanup and game exit here
	/*
	//draw image of this object in the field
	window* pWind = pGame->getWind();
	pWind->DrawImage(image_path, RefPoint.x, RefPoint.y, width, height);
	*/
	cout << "Icon Chick Clicked" << endl;
}

// Phase 1 - Task 4
Cow::Cow(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) :
	Animal(r_pGame, r_point, r_width, r_height, img_path)
{
	normal_image_path = "images\\cow.jpg";
	sick_image_path = "images\\cow.png";
	isSick = false;
	productCount = 0;
	curr_pos = r_point;
	curr_vel.x = 0;
	curr_vel.y = 0;
}

void Cow::draw() const
{
	window* pWind = pGame->getWind();
	if (isSick == true) {
		pWind->DrawImage(sick_image_path, curr_pos.x, curr_pos.y, width, height);
	}
	else {
		pWind->DrawImage(normal_image_path, curr_pos.x, curr_pos.y, width, height);
	}
}

void Cow::getSick()
{
	isSick = true;
}

void Cow::moveStep()
{
	curr_pos.x = curr_pos.x + curr_vel.x;
	curr_pos.y = curr_pos.y + curr_vel.y;
}

Wolf::Wolf(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : Animal(r_pGame, r_point, r_width, r_height, img_path)
{
}

void Wolf::moveStep()
{
	cout << "Wolf Clicked" << endl;
}
