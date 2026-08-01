#pragma once
#include "../CMUgraphicsLib/CMUgraphics.h"
#include "../UI/Toolbar.h"
#include "../UI/BudgetBar.h"
#include "../UI/StatusBar.h"

class Game
{
private:
	window* pWind;
	Toolbar* gameToolbar;
	Budgetbar* gameBudgetbar;
	StatusBar* gameStatusBar;

public:
	int budget = 2000;
	int timer = 0;
	int goal = 0;
	int level = 1;
	int animalCount = 0;
	int animalsBuyingPrice = 100;
	int waterBuyingPrice = 50;

	Game();
	~Game();

	clicktype getMouseClick(int& x, int& y) const;
	string getSrting() const;

	window* CreateWind(int, int, int, int) const;
	void createToolbar();
	void createBudgetbar();
	void createStatusBar();
	void clearBudget() const;
	void printBudget(string msg) const;
	void clearStatusBar() const;

	void printMessage(string msg) const;

	void go();

	window* getWind() const;
};
