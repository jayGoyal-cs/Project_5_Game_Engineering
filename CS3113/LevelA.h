#ifndef LEVELA_H
#define LEVELA_H

#include "WindowLevel.h"

// Level 1: One bridge, carry the wizard across the gap
class LevelA : public WindowLevel
{
public:
    LevelA(Vector2 origin, const char *bgHexCode);
};

#endif // LEVELA_H
