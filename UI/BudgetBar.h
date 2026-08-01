#ifndef BUDGETBAR_H
#define BUDGETBAR_H

#include "../CMUgraphicsLib/CMUgraphics.h"
#include "../Core/Drawable.h" // Update path if Drawable is in a different folder
#include <string>
#include <ctime>

// Forward declarations of game objects
class Chick;
class Cow;
class Dog;
class Water;

// Enum for indexing icons in the toolbar
enum BudgetBarIconType {
	ICON_COW,
	ICON_CHICK,
	ICON_WATER,
	ICON_DOG,
	ANIMAL_COUNT, // Total number of interactive icons (4)
	ICON_EXIT
};

// ============================================================================
// BASE ICON CLASS
// Inherits from your Drawable struct which provides RefPoint, width, height, and pGame
// ============================================================================
class BudgetbarIcon : public Drawable {
protected:
	std::string image_path;

public:
	BudgetbarIcon(Game* r_pGame, point r_point, int r_width, int r_height, std::string img_path);
	virtual ~BudgetbarIcon() {}

	virtual void draw() const override;
	virtual void onClick() = 0;
};

// ============================================================================
// CHICK ICON
// ============================================================================
class ChickIcon : public BudgetbarIcon {
public:
	Chick** chickList;
	point positions[15];
	int count;

	ChickIcon(Game* r_pGame, point r_point, int r_width, int r_height, std::string img_path);
	virtual ~ChickIcon() { delete[] chickList; }

	virtual void draw() const override;
	virtual void onClick() override;
};

// ============================================================================
// COW ICON
// ============================================================================
class CowIcon : public BudgetbarIcon {
public:
	Cow** cowList;
	point positions[15];
	int count;

	CowIcon(Game* r_pGame, point r_point, int r_width, int r_height, std::string img_path);
	virtual ~CowIcon() { delete[] cowList; }

	virtual void draw() const override;
	virtual void onClick() override;
};

// ============================================================================
// DOG ICON
// ============================================================================
class DogIcon : public BudgetbarIcon {
public:
	Dog** dogList; 
	point positions[10];
	int count;

	DogIcon(Game* r_pGame, point r_point, int r_width, int r_height, std::string img_path);
	virtual ~DogIcon() { delete[] dogList; }

	virtual void draw() const override;
	virtual void onClick() override;
};

// ============================================================================
// WATER ICON
// ============================================================================
class WaterIcon : public BudgetbarIcon {
public:
	Water** WaterList; 
	point positions[15];
	time_t spawnTime[15];
	int count;

	WaterIcon(Game* r_pGame, point r_point, int r_width, int r_height, std::string img_path);
	virtual ~WaterIcon() { delete[] WaterList; }

	virtual void draw() const override;
	virtual void onClick() override;
};

// ============================================================================
// MAIN BUDGETBAR CONTROLLER
// ============================================================================
class Budgetbar : public Drawable {
private:
	BudgetbarIcon** iconsList;
	std::string iconsImages[ANIMAL_COUNT];

public:
	Budgetbar(Game* r_pGame, point r_point, int r_width, int r_height);
	~Budgetbar();

	virtual void draw() const override;
	void drawAnimals() const;
	bool handleClick(int x, int y);

	int getAnimalCount() const;
	int getCowCount() const;
	int getChickCount() const;

	void moveAnimals();
	void handleAnimalBreeding();
};

#endif // BUDGETBAR_H
