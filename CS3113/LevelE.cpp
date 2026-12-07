#include "LevelE.h"

// Level 5: Turn around in bridge 0 then go up to the goal
// Window = { x, y, columns, rows, movable }
// Bridges have to be crossed in this order
// Flip zones, slimes and holes = { window, column, width }
LevelE::LevelE(Vector2 origin, const char *bgHexCode)
    : WindowLevel(origin, bgHexCode, LEVEL_E, LEVEL_F,
                  { 0.05f, 0.62f, 10, 6, false },    // start
                  { 0.06f, 0.08f, 10, 6, false },    // goal
                  {          // bridges
                      { 0.62f, 0.55f, 10, 6, true },    // bridge 0
                      { 0.40f, 0.10f,  9, 6, true },    // bridge 1
                  })
{
    mFlipZones  = { { "bridge0", 7, 1 } };
    mGoalColumn = 2;
}
