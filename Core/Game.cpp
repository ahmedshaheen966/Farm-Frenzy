#include "Game.h"
#include "../Config/GameConfig.h"

Game::Game()
{
	pWind = CreateWind(config.windWidth, config.windHeight, config.wx, config.wy);
	pWind->SetBuffering(true); // Double buffering prevents screen flicker

	pCurrentLevel = new level(currentLevelNum);
	remainingTime = pCurrentLevel->get_time_level();
	statusMessage = "Ready...";

	createToolbar();
	createBudgetbar();
	createStatusBar();
	drawFieldBoundary();
	createFoodArea();
}

Game::~Game()
{
	delete gameBudgetbar;
	delete gameToolbar;
	delete gameStatusBar;
	delete gameFoodArea;
	delete pCurrentLevel;
	delete pWind;
}

clicktype Game::getMouseClick(int& x, int& y) const
{
	return pWind->WaitMouseClick(x, y);
}

string Game::getString() const
{
	string Label;
	char Key;
	keytype ktype;
	pWind->FlushKeyQueue();
	while (1)
	{
		ktype = pWind->WaitKeyPress(Key);
		if (ktype == ESCAPE)
			return "";
		if (Key == 13)
			return Label;
		if (Key == 8)
			if (Label.size() > 0)
				Label.resize(Label.size() - 1);
			else
				Key = '\0';
		else
			Label += Key;
		printMessage(Label);
	}
}

window* Game::CreateWind(int w, int h, int x, int y) const
{
	window* pW = new window(w, h, x, y);
	pW->SetBrush(config.bkGrndColor);
	pW->SetPen(config.bkGrndColor, 1);
	pW->DrawRectangle(0, 0, w, h);
	return pW;
}

void Game::createToolbar()
{
	point toolbarUpperleft = { 0, 0 };
	gameToolbar = new Toolbar(this, toolbarUpperleft, 0, config.toolBarHeight);
}

void Game::createBudgetbar()
{
	point budgetbarUpperleft = { 0, config.toolBarHeight };
	gameBudgetbar = new Budgetbar(this, budgetbarUpperleft, 0, config.toolBarHeight);
}

void Game::createStatusBar()
{
	point statusbarUpperleft = { 0, config.windHeight - config.statusBarHeight };
	gameStatusBar = new StatusBar(this, statusbarUpperleft, config.windWidth, config.statusBarHeight);
}

void Game::createFoodArea()
{
	point foodAreaPos;
	foodAreaPos.x = config.windWidth / 2 - 40;
	foodAreaPos.y = (config.toolBarHeight * 2) + 100;
	gameFoodArea = new FoodArea(this, foodAreaPos, 80, 80, "images\\Food area.jpg");
}

void Game::drawFieldBoundary() const
{
	int topY = 2 * config.toolBarHeight;
	int bottomY = config.windHeight - config.statusBarHeight;

	pWind->SetPen(BLACK, 3);
	pWind->DrawRectangle(0, topY, config.windWidth, bottomY, FRAME);
}

void Game::clearBudget() const
{
	pWind->SetPen(config.bkGrndColor, 1);
	pWind->SetBrush(config.bkGrndColor);
	pWind->DrawRectangle(config.windWidth - 300, config.toolBarHeight, config.windWidth, 2 * config.toolBarHeight);
}

void Game::printBudget(string msg) const
{
	clearBudget();
	pWind->SetPen(config.penColor);
	pWind->SetFont(20, BOLD, BY_NAME, "Arial");
	pWind->DrawString(config.windWidth - 250, config.toolBarHeight + 10, msg);
}

void Game::clearStatusBar() const
{
	pWind->SetPen(config.statusBarColor, 1);
	pWind->SetBrush(config.statusBarColor);
	pWind->DrawRectangle(0, config.windHeight - config.statusBarHeight, config.windWidth, config.windHeight);
}

void Game::printMessage(string msg) const
{
	statusMessage = msg;
}

void Game::drawStatusBarInfo() const
{
	clearStatusBar();
	pWind->SetPen(WHITE);
	pWind->SetFont(18, BOLD, BY_NAME, "Arial");

	int textY = config.windHeight - (int)(0.7 * config.statusBarHeight);

	pWind->DrawString(10, textY, statusMessage);
	pWind->DrawString(280, textY, "Timer: " + to_string(remainingTime));
	pWind->DrawString(420, textY, "Goal: " + to_string(getLevelGoal()));
	pWind->DrawString(560, textY, "Level: " + to_string(currentLevelNum));
	pWind->DrawString(700, textY, "Animals: " + to_string(animalCount));
}

int Game::getLevelGoal() const
{
	return pCurrentLevel->get_level_gool();
}

void Game::pauseGame()
{
	isPaused = true;
	printMessage("Paused...");
}

void Game::resumeGame()
{
	isPaused = false;
	printMessage("Ready...");
}

window* Game::getWind() const
{
	return pWind;
}

void Game::go()
{
	int x, y;
	bool isExit = false;
	clicktype click;
	int elapsedMs = 0;
	const int tickMs = 50;

	pWind->ChangeTitle("- - - - - - - - - - Farm Frenzy (CIE101-project) - - - - - - - - - -");

	do
	{
		// Access icons from Budgetbar
		ChickIcon* chickIcon = gameBudgetbar->getChickIcon();
		CowIcon* cowIcon = gameBudgetbar->getCowIcon();
		WolfIcon* wolfIcon = gameBudgetbar->getWolfIcon();

		// 1. Clear background
		pWind->SetBrush(config.bkGrndColor);
		pWind->SetPen(config.bkGrndColor, 1);
		pWind->DrawRectangle(0, 2 * config.toolBarHeight, config.windWidth, config.windHeight - config.statusBarHeight);

		// 2. Draw static UI elements
		gameToolbar->draw();
		drawFieldBoundary();
		gameFoodArea->draw();
		gameBudgetbar->draw();

		// 3. Movement and Collisions (Only when NOT paused)
		if (!isPaused)
		{
			// Task 30: Move animals & bounce on boundaries
			for (int i = 0; i < chickIcon->count; i++) chickIcon->chickList[i]->moveStep();
			for (int i = 0; i < cowIcon->count; i++)   cowIcon->cowList[i]->moveStep();
			for (int i = 0; i < wolfIcon->count; i++)  wolfIcon->wolfList[i]->moveStep();

			// Task 31: Farm animals eat food
			for (int i = 0; i < chickIcon->count; i++)
			{
				if (chickIcon->chickList[i]->checkCollision(gameFoodArea->getPos(), gameFoodArea->getWidth(), gameFoodArea->getHeight()))
				{
					if (gameFoodArea->getFoodCount() > 0)
					{
						gameFoodArea->decreaseFood(1);
						chickIcon->chickList[i]->increaseFoodCount(1);
					}
				}
			}
			for (int i = 0; i < cowIcon->count; i++)
			{
				if (cowIcon->cowList[i]->checkCollision(gameFoodArea->getPos(), gameFoodArea->getWidth(), gameFoodArea->getHeight()))
				{
					if (gameFoodArea->getFoodCount() > 0)
					{
						gameFoodArea->decreaseFood(1);
						cowIcon->cowList[i]->increaseFoodCount(1);
					}
				}
			}

			// Task 32: Wolf eats animals upon collision
			for (int w = 0; w < wolfIcon->count; w++)
			{
				Wolf* pWolf = wolfIcon->wolfList[w];
				if (!pWolf) continue;

				// Check Chick collision
				for (int i = 0; i < chickIcon->count; i++)
				{
					if (pWolf->checkCollision(chickIcon->chickList[i]->getPos(), chickIcon->chickList[i]->getWidth(), chickIcon->chickList[i]->getHeight()))
					{
						delete chickIcon->chickList[i];
						for (int j = i; j < chickIcon->count - 1; j++)
							chickIcon->chickList[j] = chickIcon->chickList[j + 1];
						chickIcon->chickList[chickIcon->count - 1] = nullptr;
						chickIcon->count--;
						statusMessage = "A wolf ate a chick!";
						break;
					}
				}

				// Check Cow collision
				for (int i = 0; i < cowIcon->count; i++)
				{
					if (pWolf->checkCollision(cowIcon->cowList[i]->getPos(), cowIcon->cowList[i]->getWidth(), cowIcon->cowList[i]->getHeight()))
					{
						delete cowIcon->cowList[i];
						for (int j = i; j < cowIcon->count - 1; j++)
							cowIcon->cowList[j] = cowIcon->cowList[j + 1];
						cowIcon->cowList[cowIcon->count - 1] = nullptr;
						cowIcon->count--;
						statusMessage = "A wolf ate a cow!";
						break;
					}
				}
			}
		}

		// Update total active farm animals count
		animalCount = chickIcon->count + cowIcon->count;

		// 4. Draw all animals
		for (int i = 0; i < chickIcon->count; i++) chickIcon->chickList[i]->draw();
		for (int i = 0; i < cowIcon->count; i++)   cowIcon->cowList[i]->draw();
		for (int i = 0; i < wolfIcon->count; i++)  wolfIcon->wolfList[i]->draw();

		// 5. Render UI Text
		drawStatusBarInfo();
		string budget_string = "BUDGET = $" + to_string(budget);
		printBudget(budget_string);

		pWind->UpdateBuffer();

		// 6. Handle Mouse Input
		click = pWind->GetMouseClick(x, y);
		if (click != NO_CLICK)
		{
			if (y >= 0 && y < config.toolBarHeight)
			{
				isExit = gameToolbar->handleClick(x, y);
			}
			else if (y >= config.toolBarHeight && y < 2 * config.toolBarHeight)
			{
				isExit = gameBudgetbar->handleClick(x, y);
			}
		}

		Sleep(tickMs);
		elapsedMs += tickMs;

		if (elapsedMs >= 1000)
		{
			elapsedMs = 0;
			if (!isPaused && remainingTime > 0)
			{
				remainingTime = remainingTime - 1;
			}
		}

	} while (!isExit);
}
