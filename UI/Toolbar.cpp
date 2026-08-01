#include "Toolbar.h"
#include "../Config/GameConfig.h"
#include "../Core/Game.h"
using namespace std;

ToolbarIcon::ToolbarIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : Drawable(r_pGame, r_point, r_width, r_height)
{
    image_path = img_path;
}

ToolbarIcon::~ToolbarIcon()
{
}

void ToolbarIcon::draw() const
{
    window* pWind = pGame->getWind();
    pWind->DrawImage(image_path, RefPoint.x, RefPoint.y, width, height);
}

RestartIcon::RestartIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{}

void RestartIcon::onClick()
{
}

ExitIcon::ExitIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{}

void ExitIcon::onClick()
{
}

CowIcon::CowIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{
}

void CowIcon::onClick()
{
    cout << "Cow Icon Clicked" << endl;
}


WolfIcon::WolfIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{
}

void WolfIcon::onClick()
{
    cout << "Wolf Icon Clicked" << endl;
}


FoodAreaIcon::FoodAreaIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{
}

void FoodAreaIcon::onClick()
{
    cout << "Food Area Icon Clicked" << endl;
}

PauseIcon::PauseIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{}

void PauseIcon::draw() const
{
    window* pWind = pGame->getWind();
    pWind->SetBrush((unsigned char)200, (unsigned char)200, (unsigned char)200);
    pWind->SetPen(BLACK, 1);
    pWind->DrawRectangle(RefPoint.x, RefPoint.y, RefPoint.x + width, RefPoint.y + height, FILLED);
    pWind->DrawString(RefPoint.x + width / 2 - 5, RefPoint.y + height / 2 - 5, "P");
}

void PauseIcon::onClick()
{
}

ResumeIcon::ResumeIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{}

void ResumeIcon::draw() const
{
    window* pWind = pGame->getWind();
    pWind->SetBrush((unsigned char)200, (unsigned char)200, (unsigned char)200);
    pWind->SetPen(BLACK, 1);
    pWind->DrawRectangle(RefPoint.x, RefPoint.y, RefPoint.x + width, RefPoint.y + height, FILLED);
    pWind->DrawString(RefPoint.x + width / 2 - 5, RefPoint.y + height / 2 - 5, "R");
}

void ResumeIcon::onClick()
{
}

SaveIcon::SaveIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{}

void SaveIcon::draw() const
{
    window* pWind = pGame->getWind();
    pWind->SetBrush((unsigned char)200, (unsigned char)200, (unsigned char)200);
    pWind->SetPen(BLACK, 1);
    pWind->DrawRectangle(RefPoint.x, RefPoint.y, RefPoint.x + width, RefPoint.y + height, FILLED);
    pWind->DrawString(RefPoint.x + width / 2 - 5, RefPoint.y + height / 2 - 5, "S");
}

void SaveIcon::onClick()
{
}

LoadGameIcon::LoadGameIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{}

void LoadGameIcon::draw() const
{
    window* pWind = pGame->getWind();
    pWind->SetBrush((unsigned char)200, (unsigned char)200, (unsigned char)200);
    pWind->SetPen(BLACK, 1);
    pWind->DrawRectangle(RefPoint.x, RefPoint.y, RefPoint.x + width, RefPoint.y + height, FILLED);
    pWind->DrawString(RefPoint.x + width / 2 - 5, RefPoint.y + height / 2 - 5, "L");
}

void LoadGameIcon::onClick()
{
}

Toolbar::Toolbar(Game* r_pGame, point r_point, int r_width, int r_height) : Drawable(r_pGame, r_point, r_width, r_height)
{
    iconsImages[ICON_RESTART] = "images\\RESTART.jpg";
    iconsImages[ICON_PAUSE] = "";
    iconsImages[ICON_RESUME] = "";
    iconsImages[ICON_SAVE] = "";
    iconsImages[ICON_LOAD] = "";
    iconsImages[ICON_EXIT] = "images\\EXIT.jpg";
    iconsImages[ICON_Cow] = "images\\Cow.jpg";
    iconsImages[ICON_Wolf] = "images\\Wolf.jpg";
    iconsImages[ICON_FoodArea] = "images\\FoodArea.jpg";

    point p;
    p.x = 0;
    p.y = 0;

    iconsList = new ToolbarIcon * [ICON_COUNT];

    iconsList[ICON_RESTART] = new RestartIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_RESTART]);
    p.x += config.iconWidth;

    iconsList[ICON_PAUSE] = new PauseIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_PAUSE]);
    p.x += config.iconWidth;

    iconsList[ICON_RESUME] = new ResumeIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_RESUME]);
    p.x += config.iconWidth;

    iconsList[ICON_SAVE] = new SaveIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_SAVE]);
    p.x += config.iconWidth;

    iconsList[ICON_LOAD] = new LoadGameIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_LOAD]);
    p.x += config.iconWidth;

    iconsList[ICON_EXIT] = new ExitIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_EXIT]);

    iconsList[ICON_Cow] = new CowIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_Cow]);

    p.x += config.iconWidth;

    iconsList[ICON_Wolf] = new WolfIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_Wolf]);

    p.x += config.iconWidth;

    iconsList[ICON_FoodArea] = new FoodAreaIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_FoodArea]);

    p.x += config.iconWidth;
}
}

Toolbar::~Toolbar()
{
    for (int i = 0; i < ICON_COUNT; i++)
        delete iconsList[i];
    delete iconsList;
}

void Toolbar::draw() const
{
    for (int i = 0; i < ICON_COUNT; i++)
        iconsList[i]->draw();

    window* pWind = pGame->getWind();
    pWind->SetPen(BLACK, 3);
    pWind->DrawLine(0, config.toolBarHeight, pWind->GetWidth(), config.toolBarHeight);
}

bool Toolbar::handleClick(int x, int y)
{
    if (x > ICON_COUNT * config.iconWidth)
        return false;

    int clickedIconIndex = (x / config.iconWidth);
    iconsList[clickedIconIndex]->onClick();

    if (clickedIconIndex == ICON_EXIT) return true;
    return false;
}
