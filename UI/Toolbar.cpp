#include "Toolbar.h"
#include "../Config/GameConfig.h"
#include "../Core/Game.h"
#include <fstream>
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
{
}

<<<<<<< HEAD
// Task 27: Restart Game Logic
=======
>>>>>>> origin/main
void RestartIcon::onClick()
{
    pGame->budget = 2000;
    pGame->animalCount = 0;
    pGame->isPaused = false;
    pGame->remainingTime = 120; // Resets game timer
    pGame->printMessage("Game Restarted!");
}

ExitIcon::ExitIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{
}

void ExitIcon::onClick()
{
}

PauseIcon::PauseIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{
}

<<<<<<< HEAD
// Task 26: Pause Action
=======

>>>>>>> origin/main
void PauseIcon::onClick()
{
    pGame->pauseGame();
    pGame->printMessage("Paused...");
}

ResumeIcon::ResumeIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{
}

<<<<<<< HEAD
// Task 26: Resume Action
=======
>>>>>>> origin/main
void ResumeIcon::onClick()
{
    pGame->resumeGame();
    pGame->printMessage("Ready...");
}

SaveIcon::SaveIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{
}

<<<<<<< HEAD
// Task 28: Save Game State to File
=======
>>>>>>> origin/main
void SaveIcon::onClick()
{
    ofstream saveFile("save.txt");
    if (saveFile.is_open())
    {
        saveFile << pGame->currentLevelNum << " "
            << pGame->budget << " "
            << pGame->remainingTime << " "
            << pGame->animalCount << endl;
        saveFile.close();
        pGame->printMessage("Game Saved Successfully!");
    }
    else
    {
        pGame->printMessage("Error Saving Game!");
    }
}

LoadGameIcon::LoadGameIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{
}

<<<<<<< HEAD
// Task 29: Load Game State from File
=======

>>>>>>> origin/main
void LoadGameIcon::onClick()
{
    ifstream loadFile("save.txt");
    if (loadFile.is_open())
    {
        loadFile >> pGame->currentLevelNum
            >> pGame->budget
            >> pGame->remainingTime
            >> pGame->animalCount;
        loadFile.close();
        pGame->printMessage("Game Loaded Successfully!");
    }
    else
    {
        pGame->printMessage("No Saved File Found!");
    }
}

Toolbar::Toolbar(Game* r_pGame, point r_point, int r_width, int r_height) : Drawable(r_pGame, r_point, r_width, r_height)
{
    iconsImages[ICON_RESTART] = "images\\RESTART.jpg";
    iconsImages[ICON_PAUSE] = "images\\PAUSE.jpg";
    iconsImages[ICON_RESUME] = "images\\RESUME.jpg";
    iconsImages[ICON_SAVE] = "images\\SAVE.jpg";
    iconsImages[ICON_LOAD] = "images\\LOAD.jpg";
    iconsImages[ICON_EXIT] = "images\\EXIT.jpg";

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
}

Toolbar::~Toolbar()
{
    for (int i = 0; i < ICON_COUNT; i++)
        delete iconsList[i];
    delete[] iconsList;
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
<<<<<<< HEAD
}
=======
}
>>>>>>> origin/main
