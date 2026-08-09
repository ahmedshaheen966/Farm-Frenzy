#include "StatusBar.h"
#include "../Config/GameConfig.h"
#include "../Core/Game.h"
#include <string>
using namespace std;

StatusBar::StatusBar(Game* r_pGame, point r_point, int r_width, int r_height) : Drawable(r_pGame, r_point, r_width, r_height)
{
}

void StatusBar::draw() const
{
    window* pWind = pGame->getWind();
    int barY = pWind->GetHeight() - config.statusBarHeight;

    pWind->SetPen(WHITE, 2);
    pWind->DrawLine(0, barY, pWind->GetWidth(), barY);

    string timer_txt = "Timer: " + to_string(pGame->remainingTime);
    string goal_txt = "Goal: " + to_string(pGame->getLevelGoal());
    string level_txt = "Level: " + to_string(pGame->currentLevelNum);
    string animal_count_txt = "Animals: " + to_string(pGame->animalCount);

    int textY = barY + 5;

    pWind->SetPen(WHITE, 1);
    pWind->SetFont(18, BOLD, BY_NAME, "Arial");
    pWind->DrawString(150, textY, timer_txt);
    pWind->DrawString(300, textY, goal_txt);
    pWind->DrawString(450, textY, level_txt);
    pWind->DrawString(600, textY, animal_count_txt);
<<<<<<< HEAD
}
=======
}
>>>>>>> origin/main
