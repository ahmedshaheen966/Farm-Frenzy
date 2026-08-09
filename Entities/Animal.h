<<<<<<< HEAD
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
	virtual void moveTowardFood(point foodPos); // Task 14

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
	int productsCount = 0;

public:
	Cow(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	void setSick(bool state);
	virtual void draw() const override;
	virtual void moveStep() override;
	void addProduct() {
		productsCount++;
		if (productsCount >= 10) setSick(true); // Task 37
	}
};

class Wolf : public Animal
{
private:
	int clickCount = 0; // Task 33

public:
	Wolf(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	virtual void moveStep() override;

	// Task 36
	void setSpeed(int speedX, int speedY)
	{
		curr_vel.x = speedX;
		curr_vel.y = speedY;
	}

	// Task 33
	bool registerClick(int clickX, int clickY) {
		if (clickX >= curr_pos.x && clickX <= curr_pos.x + width &&
			clickY >= curr_pos.y && clickY <= curr_pos.y + height) {
			clickCount++;
			return true;
		}
		return false;
	}
	int getClickCount() const { return clickCount; }
};
=======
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
>>>>>>> origin/main
