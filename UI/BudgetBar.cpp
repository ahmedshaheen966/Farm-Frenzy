 #include "Budgetbar.h"
#include "../Config/GameConfig.h"
#include "../Core/Game.h"
#include <iostream>
#include <ctime>
using namespace std;


BudgetbarIcon::BudgetbarIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : Drawable(r_pGame, r_point, r_width, r_height)
{
	image_path = img_path;
}

void BudgetbarIcon::draw() const
{
	//draw image of this object
	window* pWind = pGame->getWind();
	pWind->DrawImage(image_path, RefPoint.x, RefPoint.y, width, height);
}

ChickIcon::ChickIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : BudgetbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{
	chickList = new Chick * [15];
	for (int i = 0; i < 15; i++) {
		chickList[i] = nullptr;
	}
}

void ChickIcon::draw() const
{
	window* pWind = pGame->getWind();
	pWind->DrawImage(image_path, RefPoint.x, RefPoint.y, width, height);
	pWind->SetPen(BLUE, 2);
	pWind->SetFont(18, BOLD, BY_NAME, "Arial");
	string countStr = "x" + to_string(count);
	pWind->DrawString(RefPoint.x + 5, RefPoint.y + height - 20, countStr);
}

//added cow icon
CowIcon::CowIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : BudgetbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{
	cowList = new Cow * [15];
	for (int i = 0; i < 15; i++)
		cowList[i] = nullptr;
}
void CowIcon::draw() const
{
	window* pWind = pGame->getWind();
	pWind->DrawImage(image_path, RefPoint.x, RefPoint.y, width, height);
	pWind->SetPen(BLUE, 2);
	pWind->SetFont(18, BOLD, BY_NAME, "Arial");
	string countStr = "x" + to_string(count);
	pWind->DrawString(RefPoint.x + 5, RefPoint.y + height - 20, countStr);
}

void ChickIcon::onClick()
{
	
	cout << "Icon Chick Clicked" << endl;

	if (pGame->budget >= 100 && count < 15) {
		pGame->budget -= 100;

		point p;
		std::random_device rd;
		std::mt19937 gen(rd());

	
		int minX = 100;
		int maxX = config.windWidth - 150;
		int minY = 2 * config.toolBarHeight + 60;
		int maxY = config.windHeight - 160;

		std::uniform_int_distribution<int> distX(minX, maxX);
		std::uniform_int_distribution<int> distY(minY, maxY);

		bool invalidPosition = true;
		do {
			p.x = distX(gen);
			p.y = distY(gen);

		
			bool insideWarehouseX = (p.x > 850 && p.x < 1060);
			bool insideWarehouseY = (p.y > 100 && p.y < 300);

			if (!(insideWarehouseX && insideWarehouseY)) {
				invalidPosition = false; // The spot is clear!
			}
		} while (invalidPosition);
		
		chickList[count] = new Chick(pGame, p, 50, 50, image_path);
		positions[count] = p;
		chickList[count]->draw();

		// Draw the order number
		window* pWind = pGame->getWind();
		pWind->SetPen(BLUE, 2);
		pWind->SetFont(18, BOLD, BY_NAME, "Arial");
		string orderStr = to_string(count + 1);
		pWind->DrawString(p.x + 10, p.y - 20, orderStr);

		count++;
		this->draw(); // Redraw the icon to update the counter text (x1, x2, etc.)
	}
}

void CowIcon::onClick()
{
	
	cout << "Icon Cow Clicked" << endl;

	if (pGame->budget >= 100 && count < 15) {
		pGame->budget -= 100;

		point p;
		std::random_device rd;
		std::mt19937 gen(rd());

		int minX = 100;
		int maxX = config.windWidth - 150;
		int minY = 2 * config.toolBarHeight + 60;
		int maxY = config.windHeight - 160;

		std::uniform_int_distribution<int> distX(minX, maxX);
		std::uniform_int_distribution<int> distY(minY, maxY);

		bool invalidPosition = true;
		do {
			p.x = distX(gen);
			p.y = distY(gen);

			bool insideWarehouseX = (p.x > 850 && p.x < 1060);
			bool insideWarehouseY = (p.y > 100 && p.y < 300);

			if (!(insideWarehouseX && insideWarehouseY)) {
				invalidPosition = false; // The spot is clear!
			}
		} while (invalidPosition);

		cowList[count] = new Cow(pGame, p, 50, 50, image_path);
		positions[count] = p;
		cowList[count]->draw();


		window* pWind = pGame->getWind();
		pWind->SetPen(BLUE, 2);
		pWind->SetFont(18, BOLD, BY_NAME, "Arial");
		string orderStr = to_string(count + 1);
		pWind->DrawString(p.x + 10, p.y - 20, orderStr);

		count++;
		this->draw(); 
	}
}

DogIcon::DogIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path)
	: BudgetbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{
	dogList = new Dog * [10];
	for (int i = 0; i < 10; i++)
		dogList[i] = nullptr;
	count = 0;
}
void DogIcon::onClick()
{
	if (pGame->budget < 300) {
		pGame->printMessage("Not enough budget to buy a Dog! (Cost: $300)");
		return;}
	if (count >= 10) {
		pGame->printMessage("Maximum dogs reached!");
		return;}
	pGame->budget -= 300;

	std::mt19937 gen(std::random_device{}());
	std::uniform_int_distribution<int> distX(range_min_x, range_max_x);
	std::uniform_int_distribution<int> distY(range_min_y, range_max_y);
	point p;
	p.x = distX(gen);
	p.y = distY(gen);

	dogList[count] = new Dog(pGame, p, 55, 55, "images\\dog.jpg");
	positions[count] = p;
	dogList[count]->draw();   
	count++;
	pGame->printMessage("Dog placed! Cost: $300");
}
void DogIcon::draw() const
{
	window* pWind = pGame->getWind();
	pWind->DrawImage(image_path, RefPoint.x, RefPoint.y, width, height);
}

WaterIcon::WaterIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : BudgetbarIcon(r_pGame, r_point, r_width, r_height, img_path)
{
	WaterList = new Water * [15];
	for (int i = 0; i < 15; i++)
		WaterList[i] = nullptr;
}
void WaterIcon::draw() const
{
    window* pWind = pGame->getWind();
    pWind->DrawImage(image_path, RefPoint.x, RefPoint.y, width, height);

    for (int i = 0; i < count; i++)
    {
        if (WaterList[i] == nullptr) continue;

        int secondsLeft = 60 - (int)(time(nullptr) - spawnTime[i]);

        if (secondsLeft <= 0)
        {
            point p = positions[i];    // FIXED — use our saved position
            pWind->SetPen(WHITE, 1);
            pWind->SetBrush(color(200, 220, 220));
            pWind->DrawRectangle(p.x, p.y, p.x + 60, p.y + 60);
            delete WaterList[i];
            WaterList[i] = nullptr;
        }
        else
        {
            WaterList[i]->draw();
            point p = positions[i];    // FIXED — use our saved position
            pWind->SetPen(BLUE, 2);
            pWind->SetFont(18, BOLD, BY_NAME, "Arial");
            string countStr = to_string(secondsLeft);
            pWind->DrawString(p.x + 10, p.y - 20, countStr);
        }
    }
}

void WaterIcon::onClick()
{
	
	cout << "Icon Water Clicked" << endl;
	if (pGame->budget >= 10 && count < 15) {

		pGame->budget -= 10;

		point p;

		int minX = 100;
		int maxX = config.windWidth - 100 - 60; // Subtract image width (60)

		int minY = 2 * config.toolBarHeight + 50;
		int maxY = config.windHeight - config.statusBarHeight - 50 - 60; // Subtract image height (60)

		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_int_distribution<int> dist1(minX, maxX);
		std::uniform_int_distribution<int> dist2(minY, maxY);

	
		bool invalidPosition = true;
		do {
			p.x = dist1(gen);
			p.y = dist2(gen);

			// Warehouse is roughly at X: 900-1050, Y: 150-280
			// We check if the new point 'p' falls inside that box
			bool insideWarehouseX = (p.x > 850 && p.x < 1060);
			bool insideWarehouseY = (p.y > 100 && p.y < 300);

			// If NOT in warehouse, the position is valid!
			if (!(insideWarehouseX && insideWarehouseY)) {
				invalidPosition = false;
			}
		} while (invalidPosition); // Keep trying until it's safe

		
		WaterList[count] = new Water(pGame, p, 60, 60, "images\\green.jpg");

		WaterList[count]->draw();

		
		spawnTime[count] = time(nullptr);
		positions[count] = p;


		window* pWind = pGame->getWind();
		pWind->SetPen(BLUE, 2);
		pWind->SetFont(18, BOLD, BY_NAME, "Arial");
		pWind->DrawString(p.x + 10, p.y - 20, "60");

		count++;
	}

}

Budgetbar::Budgetbar(Game* r_pGame, point r_point, int r_width, int r_height) : Drawable(r_pGame, r_point, r_width, r_height)
{
	//First prepare List of images for each icon
	//To control the order of these images in the menu, reoder them in enum ICONS above	
	iconsImages[ICON_COW] = "images\\cow.jpg";
	iconsImages[ICON_CHICK] = "images\\chick.jpg";
	iconsImages[ICON_WATER] = "images\\water.jfif";
	iconsImages[ICON_DOG] = "images\\dog.jpg";

	point p;
	p.x = 0;
	p.y = config.toolBarHeight;

	iconsList = new BudgetbarIcon * [ANIMAL_COUNT];
	
	iconsList[ICON_COW] = new CowIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_COW]);
	p.x += config.iconWidth;
	//For each icon in the tool bar create an object 
	iconsList[ICON_CHICK] = new ChickIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_CHICK]);
	p.x += config.iconWidth;
    iconsList[ICON_WATER] = new WaterIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_WATER]);
    p.x += config.iconWidth;
	iconsList[ICON_DOG] = new DogIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_DOG]);
    p.x += config.iconWidth;
}

//cahnged to Animal count 
Budgetbar::~Budgetbar()
{
	for (int i = 0; i < ANIMAL_COUNT; i++)   
		delete iconsList[i];
	delete[] iconsList;												
}


void Budgetbar::draw() const
{
	for (int i = 0; i < ANIMAL_COUNT; i++){
		iconsList[i]->draw();}
	window* pWind = pGame->getWind();
	pWind->SetPen(BLUE, 1);
    pWind->SetFont(20, BOLD, ROMAN);
    pWind->DrawString(config.windWidth - 300, config.toolBarHeight-25, "Cow: $200 | Chick: $100 | Water: $10");
	pWind->SetPen(BLACK, 3);
	pWind->DrawLine(0, 2*config.toolBarHeight, pWind->GetWidth(), 2*config.toolBarHeight);
}



	void Budgetbar::drawAnimals() const
{
    window* pWind = pGame->getWind();
    pWind->SetPen(BLUE, 2);
    pWind->SetFont(18, BOLD, BY_NAME, "Arial");

    CowIcon* cowIcon = (CowIcon*)iconsList[ICON_COW];
    for (int i = 0; i < cowIcon->count; i++)
    {
        if (cowIcon->cowList[i] != nullptr)
        {
            cowIcon->cowList[i]->draw();
          
            pWind->DrawString(cowIcon->positions[i].x + 10, cowIcon->positions[i].y - 20, to_string(i + 1));
        }
    }

    ChickIcon* chickIcon = (ChickIcon*)iconsList[ICON_CHICK];
    for (int i = 0; i < chickIcon->count; i++)
    {
        if (chickIcon->chickList[i] != nullptr)
        {
            chickIcon->chickList[i]->draw();
            // ADD THIS — redraw the order number
            pWind->DrawString(chickIcon->positions[i].x + 10, chickIcon->positions[i].y - 20, to_string(i + 1));
        }
    }
	DogIcon* dogIcon = (DogIcon*)iconsList[ICON_DOG];
    for (int i = 0; i < dogIcon->count; i++) {
	    if (dogIcon->dogList[i] != nullptr)
	    	dogIcon->dogList[i]->draw();
    }

    WaterIcon* waterIcon = (WaterIcon*)iconsList[ICON_WATER];
    for (int i = 0; i < waterIcon->count; i++) {
        if (waterIcon->WaterList[i] != nullptr) 
            waterIcon->WaterList[i]->draw();
    }
}
bool Budgetbar::handleClick(int x, int y)
{
	if (x > ANIMAL_COUNT * config.iconWidth)	//click outside toolbar boundaries
		return false;



	

	int clickedIconIndex = (x / config.iconWidth);
	iconsList[clickedIconIndex]->onClick();	//execute onClick action of clicled icon

	if (clickedIconIndex == ICON_EXIT) return true;

	return false;

}
int Budgetbar::getAnimalCount() const
{
	
	int cows = ((CowIcon*)iconsList[ICON_COW])->count;
	int chicks = ((ChickIcon*)iconsList[ICON_CHICK])->count;

	return cows + chicks;
}
int Budgetbar::getCowCount() const {
    return ((CowIcon*)iconsList[ICON_COW])->count;
}

int Budgetbar::getChickCount() const {
    return ((ChickIcon*)iconsList[ICON_CHICK])->count;
}


void Budgetbar::moveAnimals()
{
	
	CowIcon* cowIcon = (CowIcon*)iconsList[ICON_COW];
	for (int i = 0; i < cowIcon->count; i++)
	{
		if (cowIcon->cowList[i] != nullptr)
		{
			cowIcon->cowList[i]->moveStep(); // Call the function we wrote above
			cowIcon->cowList[i]->update();   
		
			cowIcon->positions[i] = cowIcon->cowList[i]->getRefPoint();
		}
	}


	ChickIcon* chickIcon = (ChickIcon*)iconsList[ICON_CHICK];
	for (int i = 0; i < chickIcon->count; i++)
	{
		if (chickIcon->chickList[i] != nullptr)
		{
			chickIcon->chickList[i]->moveStep();
			chickIcon->chickList[i]->update();   

			// Sync the position array so the 'Order Number' follows the chick
			chickIcon->positions[i] = chickIcon->chickList[i]->getRefPoint();
		}
	}
}
void Budgetbar::handleAnimalBreeding()
{
	ChickIcon* chickIcon = (ChickIcon*)iconsList[ICON_CHICK];
	if (chickIcon->count < 2 || chickIcon->count >= 15) return;
	if (rand() % 100 > 1) return;
	for (int i = 0; i < chickIcon->count; i++) 
	{
		if (chickIcon->chickList[i] == nullptr) continue;

		for (int j = i + 1; j < chickIcon->count; j++) 
		{
			if (chickIcon->chickList[j] == nullptr) continue;

			point p1 = chickIcon->chickList[i]->getRefPoint();
			point p2 = chickIcon->chickList[j]->getRefPoint();


			int dx = p1.x - p2.x;
			int dy = p1.y - p2.y;
			double distance = sqrt((dx * dx) + (dy * dy));

			
			if (distance < 60) 
			{
				cout << "Chicks bred! A new baby chick has hatched!" << endl;

				int nextIndex = chickIcon->count;
				
				point babyPos;
				babyPos.x = p1.x + 15;
				babyPos.y = p1.y + 15;

				our custom "chick.jfif" path.
				
				chickIcon->chickList[nextIndex] = new Chick(pGame, babyPos, 30, 30, "images\\chick.jfif");
				chickIcon->positions[nextIndex] = babyPos;
				
				chickIcon->count++; // Increase total chick counter
				chickIcon->draw();  // Redraw the store button text counter (e.g. x2 -> x3)

				return; // Exit immediately so we don't spawn multiple babies in one frame
			}
		}
	}
}
