#include "Budgetbar.h"
#include "../Config/GameConfig.h"
#include "../Core/Game.h"
#include "../Entities/FoodArea.h"
#include <iostream>
using namespace std;

BudgetbarIcon::BudgetbarIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : Drawable(r_pGame, r_point, r_width, r_height)
{
    image_path = img_path;
}
BudgetbarIcon::~BudgetbarIcon()
{
}
void BudgetbarIcon::draw() const
{
    window* pWind = pGame->getWind();
    pWind->DrawImage(image_path, RefPoint.x, RefPoint.y, width, height);
}

ChickIcon::ChickIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) :
    BudgetbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{
    chickList = new Chick * [15];
    for (int i = 0; i < 15; i++) {
        chickList[i] = nullptr;
    }
}
ChickIcon::~ChickIcon()
{
    for (int i = 0; i < count; i++) {
        delete chickList[i];
    }
    delete[] chickList;
}
void ChickIcon::onClick()
{
    cout << "Icon Chick Clicked" << endl;
    if (pGame->budget > pGame->animalsBuyingPrice) {
        pGame->budget = pGame->budget - pGame->animalsBuyingPrice;
        pGame->clearBudget();
        string budget_string = "BUDGET = $" + to_string(pGame->budget);
        pGame->printBudget(budget_string);
        point p;
        std::random_device rd1;
        std::mt19937 gen1(rd1());
        std::uniform_int_distribution<int> dist1(range_min_x, range_max_x);
        p.x = dist1(gen1);
        std::random_device rd2;
        std::mt19937 gen2(rd2());
        std::uniform_int_distribution<int> dist2(range_min_y, range_max_y);
        p.y = dist2(gen2);
        chickList[count] = new Chick(pGame, p, 50, 50, image_path);
        chickList[count]->draw();
        count++;
    }
}


CowIcon::CowIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) :
    BudgetbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{
    cowList = new Cow * [15];
    for (int i = 0; i < 15; i++) {
        cowList[i] = nullptr;
    }
}
CowIcon::~CowIcon()
{
    for (int i = 0; i < count; i++) {
        delete cowList[i];
    }
    delete[] cowList;
}
void CowIcon::onClick()
{
    cout << "Icon Cow Clicked" << endl;
    if (pGame->budget > pGame->animalsBuyingPrice) {
        pGame->budget = pGame->budget - pGame->animalsBuyingPrice;
        pGame->clearBudget();
        string budget_string = "BUDGET = $" + to_string(pGame->budget);
        pGame->printBudget(budget_string);
        point p;
        std::random_device rd1;
        std::mt19937 gen1(rd1());
        std::uniform_int_distribution<int> dist1(range_min_x, range_max_x);
        p.x = dist1(gen1);
        std::random_device rd2;
        std::mt19937 gen2(rd2());
        std::uniform_int_distribution<int> dist2(range_min_y, range_max_y);
        p.y = dist2(gen2);
        cowList[count] = new Cow(pGame, p, 50, 50, image_path);
        cowList[count]->draw();
        count++;
    }
}

WolfIcon::WolfIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) :
    BudgetbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{
    wolfList = new Wolf * [15];
    for (int i = 0; i < 15; i++) {
        wolfList[i] = nullptr;
    }
}
WolfIcon::~WolfIcon()
{
    for (int i = 0; i < count; i++) {
        delete wolfList[i];
    }
    delete[] wolfList;
}
void WolfIcon::onClick()
{
    cout << "Icon Wolf Clicked" << endl;
    if (pGame->budget > pGame->animalsBuyingPrice) {
        pGame->budget = pGame->budget - pGame->animalsBuyingPrice;
        pGame->clearBudget();
        string budget_string = "BUDGET = $" + to_string(pGame->budget);
        pGame->printBudget(budget_string);
        point p;
        std::random_device rd1;
        std::mt19937 gen1(rd1());
        std::uniform_int_distribution<int> dist1(range_min_x, range_max_x);
        p.x = dist1(gen1);
        std::random_device rd2;
        std::mt19937 gen2(rd2());
        std::uniform_int_distribution<int> dist2(range_min_y, range_max_y);
        p.y = dist2(gen2);
        wolfList[count] = new Wolf(pGame, p, 50, 50, image_path);
        wolfList[count]->draw();
        count++;
    }
}

Budgetbar::Budgetbar(Game* r_pGame, point r_point, int r_width, int r_height) :
    Drawable(r_pGame, r_point, r_width, r_height)
{
    iconsImages[ICON_CHICK] = "images\\chick.jpg";
    iconsImages[ICON_COW]   = "images\\cow_icon.jpg";
    iconsImages[ICON_WOLF]  = "images\\Wolf_icon.jpg";
    iconsImages[ICON_FOODAREA]  = "images\\FoodArea_icon.jpg";

    point p;
    p.x = 0;
    p.y = config.toolBarHeight;
    iconsList = new BudgetbarIcon * [ANIMAL_COUNT];

    iconsList[ICON_CHICK] = new ChickIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_CHICK]);
    p.x += config.iconWidth;

    iconsList[ICON_COW] = new CowIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_COW]);
    p.x += config.iconWidth;

    iconsList[ICON_WOLF] = new WolfIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_WOLF]);
    p.x += config.iconWidth;

    iconsList[ICON_FOODAREA] = new FoodArea(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_FoodArea]);
    p.x += config.iconWidth;
}
Budgetbar::~Budgetbar()
{
    for (int i = 0; i < ANIMAL_COUNT; i++)
        delete iconsList[i];
    delete[] iconsList;
}
void Budgetbar::draw() const
{
    for (int i = 0; i < ANIMAL_COUNT; i++)
        iconsList[i]->draw();
    window* pWind = pGame->getWind();
    pWind->SetPen(BLACK, 3);
    pWind->DrawLine(0, 2 * config.toolBarHeight, pWind->GetWidth(), 2 * config.toolBarHeight);
    string budget_txt = "Budget: " + to_string(pGame->budget);
    string animal_buy_txt = "Animals Buying: " + to_string(pGame->animalsBuyingPrice);
    string water_buy_txt = "Water Buying: " + to_string(pGame->waterBuyingPrice);
    int text_y = config.toolBarHeight + 5;
    int text_x = config.iconWidth * ANIMAL_COUNT + 20;
    pWind->DrawString(text_x, text_y, budget_txt);
    pWind->DrawString(text_x + 200, text_y, animal_buy_txt);
    pWind->DrawString(text_x + 420, text_y, water_buy_txt);
}
bool Budgetbar::handleClick(int x, int y)
{
    if (x > ANIMAL_COUNT * config.iconWidth)
        return false;
    int clickedIconIndex = (x / config.iconWidth);
    iconsList[clickedIconIndex]->onClick();
    return false;
}
