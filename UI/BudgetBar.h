#pragma once
#include<string>
#include "../Core/Drawable.h"
#include "../Entities/Animal.h"
#include "../Config/GameConfig.h"
#include <random>
#include <limits>


const int range_min_x = 50;
const int range_max_x = config.windWidth - 50;
const int range_min_y = (config.toolBarHeight * 2) + 50;
const int range_max_y = config.windHeight - config.statusBarHeight - 50;


class BudgetbarIcon :public Drawable
{
protected:
	string image_path;
public:
	
	BudgetbarIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	virtual void draw() const override;
	virtual void onClick() = 0;   
};

class ChickIcon : public BudgetbarIcon
{
public:
	Chick** chickList; 
	int count = 0;
point positions[15];
	ChickIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	virtual void onClick();
 void draw() const ;
int CountGetter() const {
	return count;
}
};


class CowIcon : public BudgetbarIcon {
public:
	Cow** cowList;
	int count =0 ;
point positions[15];
	CowIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	virtual void onClick();
 void draw() const ;
int CountGetter() const{
	return count;
}
};

class WaterIcon : public BudgetbarIcon
{
public:
	Water** WaterList;
	int count = 0;
 time_t spawnTime[15];
point positions[15];
	WaterIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	void draw() const;
	virtual void onClick();
};

class DogIcon : public BudgetbarIcon
{
public:
	Dog** dogList;
	int count = 0;
	point positions[10];
	DogIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	virtual void onClick();
	void draw() const;
};

enum ANIMAL_ICONS 
{

	ICON_COW,
	ICON_CHICK,
    ICON_WATER,
    ICON_DOG,

	ANIMAL_COUNT		
};

class Budgetbar : public Drawable
{
private:
	string iconsImages[10];

public:
	Budgetbar(Game* r_pGame, point r_point, int r_width, int r_height);
	~Budgetbar();
    BudgetbarIcon** iconsList; 
	void draw() const override;
    int getAnimalCount() const;
    int getCowCount() const;
    int getChickCount() const;
	void drawAnimals() const;
void moveAnimals();
	bool handleClick(int x, int y);	
void handleAnimalBreeding();
};


