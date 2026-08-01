#pragma once
#include "../Core/Drawable.h"

class Animal :public Drawable
{
private:
	string image_path;
public:
	point curr_pos;
	point curr_vel;
	Animal(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	virtual void draw() const override;
	virtual void moveStep() = 0;   //The action that should be taken each time step
};

class Chick : public Animal
{
public:
	Chick(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	virtual void moveStep();
};

class Cow : public Animal
{
private:
	string normal_image_path;
	string sick_image_path;
public:
	bool isSick;
	int productCount;
	Cow(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	void draw() const override;
	virtual void moveStep();
	void getSick();
};

class Wolf : public Animal
{
public:
	Wolf(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	virtual void moveStep();
};
