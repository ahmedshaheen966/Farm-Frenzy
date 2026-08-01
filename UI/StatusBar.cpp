#include "StatusBar.h"
#include "../Core/Game.h"
#include "../Config/GameConfig.h"

StatusBar::StatusBar(Game* pGame, point p, int width, int height) : Drawable(pGame, p, width, height)
{
	timer = 0;
	level = 1;
	goal = 0;
	animalCount = 0;
}

StatusBar::~StatusBar()
{
}

void StatusBar::setTimer(int t)
{
	timer = t;
}

void StatusBar::setLevel(int lvl)
{
	level = lvl;
}

void StatusBar::setGoal(int g)
{
	goal = g;
}

void StatusBar::setAnimalCount(int count)
{
	animalCount = count;
}

void StatusBar::draw() const
{
	window* pWind = pGame->getWind();

	pWind->SetPen(BLACK, 2);
	pWind->DrawLine(0, RefPoint.y, pWind->GetWidth(), RefPoint.y);

	pWind->SetPen(DARKBLUE, 1);
	pWind->SetFont(18, BOLD, BY_NAME, "Arial");

	string timerText = "Timer: " + to_string(timer) + "s";
	string levelText = "Level: " + to_string(level);
	string goalText = "Goal: $" + to_string(goal);
	string animalsText = "Animals: " + to_string(animalCount);

	int textY = RefPoint.y + 10;

	pWind->DrawString(30, textY, timerText);
	pWind->DrawString(220, textY, levelText);
	pWind->DrawString(410, textY, goalText);
	pWind->DrawString(600, textY, animalsText);
}


