
#include "StatusBar.h"
#include "../Config/GameConfig.h"
#include "../Core/Game.h"
#include <string>
using namespace std;

StatusBar::StatusBar(Game* r_pGame, point r_point, int r_width, int r_height) : Drawable(r_pGame, r_point, r_width, r_height)
{
    timer = 0;
    goal = 0;
    level = 1;
    animalCount = 0;
}

StatusBar::~StatusBar()
{
}

void StatusBar::draw() const
{
    window* pWind = pGame->getWind();

    int barY = pWind->GetHeight() - config.statusBarHeight;

    pWind->SetPen(BLACK, 2);
    pWind->DrawLine(0, barY, pWind->GetWidth(), barY);

    string timer_txt = "Timer: " + to_string(timer);
    string goal_txt = "Goal: " + to_string(goal);
    string level_txt = "Level: " + to_string(level);
    string animal_count_txt = "Animals: " + to_string(animalCount);

    int textY = barY + 5;

    pWind->DrawString(10, textY, timer_txt);
    pWind->DrawString(150, textY, goal_txt);
    pWind->DrawString(290, textY, level_txt);
    pWind->DrawString(400, textY, animal_count_txt);
}
