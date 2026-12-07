#include "LevelG.h"

// Level 7: Get past the slime twice and turn around again
// Window = { x, y, columns, rows, movable }
// Bridges have to be crossed in this order
// Flip zones, slimes and holes = { window, column, width }
LevelG::LevelG(Vector2 origin, const char *bgHexCode)
    : WindowLevel(origin, bgHexCode, LEVEL_G, LEVEL_H,
                  { 0.04f, 0.12f, 10, 6, false },    // start
                  { 0.72f, 0.12f, 10, 6, false },    // goal
                  {          // bridges
                      { 0.55f, 0.62f, 12, 6, true },    // bridge 0
                      { 0.25f, 0.60f, 10, 6, true },    // bridge 1
                  })
{
    mEnemies   = { { "bridge0", 5, 2 } };
    mFlipZones = { { "bridge0", 10, 1 },     // Turn back past the slime
                   { "bridge1",  2, 1 } };   // Turn around again toward the goal
}
