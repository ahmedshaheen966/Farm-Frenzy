#pragma once
#include "../Core/Drawable.h"
using namespace std;

class StatusBar : public Drawable
{
public:
    StatusBar(Game* r_pGame, point r_point, int r_width, int r_height);
    void draw() const override;
<<<<<<< HEAD
};
=======
};
>>>>>>> origin/main
