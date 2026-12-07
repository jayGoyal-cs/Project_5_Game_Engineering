#ifndef LEVELE_H
#define LEVELE_H

#include "WindowLevel.h"

// Level 5: Turn around in bridge 0 then go up to the goal
class LevelE : public WindowLevel
{
public:
    LevelE(Vector2 origin, const char *bgHexCode);
};

#endif // LEVELE_H
