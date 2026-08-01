#ifndef STATUSBAR_H
#define STATUSBAR_H

#include <string>
#include "../Core/Drawable.h"

using namespace std;

class StatusBar : public Drawable
{
private:
	int timer;
	int level;
	int goal;
	int animalCount;

public:
	StatusBar(Game* pGame, point p, int width, int height);
	~StatusBar();

	void setTimer(int t);
	void setLevel(int lvl);
	void setGoal(int g);
	void setAnimalCount(int count);

	void draw() const override;
};

#endif
