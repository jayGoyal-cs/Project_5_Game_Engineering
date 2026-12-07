#ifndef LEVELC_H
#define LEVELC_H

#include "WindowLevel.h"

// Level 3: Three small bridges, bridge 1 is locked
class LevelC : public WindowLevel
{
public:
    LevelC(Vector2 origin, const char *bgHexCode);
};

#endif // LEVELC_H
