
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

    pWind->SetPen(BLACK, 2);
    pWind->DrawLine(0, barY, pWind->GetWidth(), barY);

    int textY = barY + 5;
    pWind->DrawString(10, textY, "Farm Frenzy");
}

