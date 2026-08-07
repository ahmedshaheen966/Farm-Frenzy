#pragma once
#include "../Core/Drawable.h"

class Animal : public Drawable
{
protected:
	string image_path;
	int eatenFoodCount = 0;

public:
	point curr_pos;
	point curr_vel;

	Animal(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	virtual void draw() const override;
	virtual void moveStep();

	bool checkCollision(point otherPos, int otherW, int otherH) const;
	void handleBoundaryCollision();

	void increaseFoodCount(int amount = 1);
	int getEatenFoodCount() const;

	point getPos() const { return curr_pos; }
	int getWidth() const { return width; }
	int getHeight() const { return height; }
};

class Chick : public Animal
{
public:
	Chick(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	virtual void moveStep() override;
};

class Cow : public Animal
{
private:
	bool isSick;

public:
	Cow(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	void setSick(bool state);
	virtual void draw() const override;
	virtual void moveStep() override;
};

class Wolf : public Animal
{
public:
	Wolf(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	virtual void moveStep() override;
};
