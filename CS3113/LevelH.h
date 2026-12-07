#ifndef LEVELH_H
#define LEVELH_H

#include "WindowLevel.h"

// Level 8: Fall through the holes into the goal
class LevelH : public WindowLevel
{
public:
    LevelH(Vector2 origin, const char *bgHexCode);
};

#endif // LEVELH_H
