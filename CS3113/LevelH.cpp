#include "LevelH.h"

// Level 8: Fall through the holes into the goal
// Window = { x, y, columns, rows, movable }
// Bridges have to be crossed in this order
// Flip zones, slimes and holes = { window, column, width }
LevelH::LevelH(Vector2 origin, const char *bgHexCode)
    : WindowLevel(origin, bgHexCode, LEVEL_H, LEVEL_I,
                  { 0.10f, 0.08f, 10, 6, false },    // start
                  { 0.10f, 0.70f, 12, 6, false },    // goal
                  {          // bridges
                      { 0.55f, 0.35f, 10, 6, true },    // bridge 0
                  })
{
    mHoles = { { "start",   7, 2 },
               { "bridge0", 5, 2 } };
}
