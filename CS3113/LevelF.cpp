#include "LevelF.h"

// Level 6: A slime guards the goal
// Window = { x, y, columns, rows, movable }
// Bridges have to be crossed in this order
// Flip zones, slimes and holes = { window, column, width }
LevelF::LevelF(Vector2 origin, const char *bgHexCode)
    : WindowLevel(origin, bgHexCode, LEVEL_F, LEVEL_G,
                  { 0.05f, 0.50f, 10, 6, false },    // start
                  { 0.70f, 0.50f, 11, 6, false },    // goal
                  {          // bridges
                      { 0.40f, 0.12f, 12, 6, true },    // bridge 0
                  })
{
    mEnemies = { { "goal", 4, 2 } };
}
