<<<<<<< HEAD
#pragma once
#include "../Core/Drawable.h"
#include <string>

using namespace std;

class FoodArea : public Drawable
{
private:
	string image_path;
	int foodCount;
	string ground_image_path; // Task 17

public:
	FoodArea(Game* r_pGame, point r_point, int r_width, int r_height, string img_path, string ground_path);

	virtual void draw() const override;

	int getFoodCount() const;
	void decreaseFood(int amount = 1);
	point getPos() const { return RefPoint; }
	int getWidth() const { return width; }
	int getHeight() const { return height; }
};
=======
#pragma once
#include "../Core/Drawable.h"
#include <string>

using namespace std;

class FoodArea : public Drawable
{
private:
	string image_path;
	int foodCount;

public:
	FoodArea(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);

	virtual void draw() const override;

	int getFoodCount() const;
	void decreaseFood(int amount = 1);
	point getPos() const { return RefPoint; }
	int getWidth() const { return width; }
	int getHeight() const { return height; }
};
>>>>>>> origin/main
