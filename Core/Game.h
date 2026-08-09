#pragma once
#include "../CMUgraphicsLib/CMUgraphics.h"
#include "../UI/Toolbar.h"
#include "../UI/BudgetBar.h"
#include "../UI/StatusBar.h"
#include "../Entities/FoodArea.h"
#include "../Entities/Animal.h"
#include "level.h"
#include <string>

using namespace std;

class Game
{
private:
	window* pWind;
	Toolbar* gameToolbar;
	Budgetbar* gameBudgetbar;
	StatusBar* gameStatusBar;
	FoodArea* gameFoodArea;
	level* pCurrentLevel;

	mutable string statusMessage;

public:
	int budget = 2000;
	int currentLevelNum = 1;
	int remainingTime;
	int animalCount = 0;
	int animalsBuyingPrice = 100;
	int waterBuyingPrice = 50;
	bool isPaused = false;
<<<<<<< HEAD
	void setupLevelWolves(); // task 36
=======
>>>>>>> origin/main

	Game();
	~Game();

	clicktype getMouseClick(int& x, int& y) const;
	string getString() const;

	window* CreateWind(int, int, int, int) const;
	void createToolbar();
	void createBudgetbar();
	void createStatusBar();
	void createFoodArea();
	void drawFieldBoundary() const;

	void clearBudget() const;
	void printBudget(string msg) const;
	void clearStatusBar() const;
	void printMessage(string msg) const;
	void drawStatusBarInfo() const;

	int getLevelGoal() const;

	void pauseGame();
	void resumeGame();

	void go();

	window* getWind() const;
<<<<<<< HEAD
};
=======
};
>>>>>>> origin/main
