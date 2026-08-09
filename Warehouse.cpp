#include "Warehouse.h"
#include "Core/Game.h"

Warehouse::Warehouse(Game* r_pGame, point r_point, int r_width, int r_height) : Drawable(r_pGame, r_point, r_width, r_height)
{
}

void Warehouse::draw() const
{
    window* pWind = pGame->getWind();

    pWind->SetBrush((unsigned char)139, (unsigned char)90, (unsigned char)43);
    pWind->SetPen(BLACK, 2);
    pWind->DrawRectangle(RefPoint.x, RefPoint.y, RefPoint.x + width, RefPoint.y + height, FILLED);

    pWind->SetPen(WHITE, 1);
    pWind->SetFont(14, BOLD, BY_NAME, "Arial");
    pWind->DrawString(RefPoint.x + 5, RefPoint.y + height / 2 - 8, "WAREHOUSE");
}
