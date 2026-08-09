#pragma once
#include "Core/Drawable.h"
#include <string>
using namespace std;

class Warehouse : public Drawable
{
public:
    Warehouse(Game* r_pGame, point r_point, int r_width, int r_height);
    virtual void draw() const override;
};