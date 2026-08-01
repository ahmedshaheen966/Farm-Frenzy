
#pragma once
#include "../Core/Drawable.h"
using namespace std;

class StatusBar : public Drawable
{
private:
    int timer;
    int goal;
    int level;
    int animalCount;
public:
    StatusBar(Game* r_pGame, point r_point, int r_width, int r_height);
    ~StatusBar();
    void draw() const override;
};
