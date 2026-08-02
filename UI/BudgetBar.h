#pragma once
#include "../Core/Drawable.h"
#include "../Entities/Animal.h"
#include "../Config/GameConfig.h"
#include "../Entities/FoodArea.h"   
#include <random>
#include <limits>
#include <string>
using namespace std;

const int range_min_x = 50;
const int range_max_x = config.windWidth - 50;
const int range_min_y = (config.toolBarHeight * 2) + 50;
const int range_max_y = config.windHeight - config.statusBarHeight - 50;

class BudgetbarIcon :public Drawable
{
private:
public:
    string image_path;
    BudgetbarIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
    ~BudgetbarIcon();
    void draw() const override;
    virtual void onClick() = 0;
};

class ChickIcon : public BudgetbarIcon
{
public:
    Chick** chickList;
    int count = 0;
    ChickIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
    ~ChickIcon();
    void onClick();
};

class CowIcon : public BudgetbarIcon
{
public:
    Cow** cowList;
    int count = 0;
    CowIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
    ~CowIcon();
    void onClick();
};

class WolfIcon : public BudgetbarIcon
{
public:
    Wolf** wolfList;
    int count = 0;
    WolfIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
    ~WolfIcon();
    void onClick();
};

enum ANIMAL_ICONS
{
    ICON_CHICK,
    ICON_COW,
    ICON_WOLF, 
    ICON_FOODAREA,
    ANIMAL_COUNT,
};

class Budgetbar : public Drawable
{
private:
    BudgetbarIcon** iconsList;
    string iconsImages[ANIMAL_COUNT];
public:
    Budgetbar(Game* r_pGame, point r_point, int r_width, int r_height);
    ~Budgetbar();
    void draw() const override;
    bool handleClick(int x, int y);
};
