#include "LevelD.h"

// Level 4: The wind plant turns the wizard around
// Window = { x, y, columns, rows, movable }
// Bridges have to be crossed in this order
// Flip zones, slimes and holes = { window, column, width }
LevelD::LevelD(Vector2 origin, const char *bgHexCode)
    : WindowLevel(origin, bgHexCode, LEVEL_D, LEVEL_E,
                  { 0.55f, 0.45f, 12, 6, false },    // start
                  { 0.05f, 0.45f, 10, 6, false },    // goal
                  {          // bridges
                      { 0.30f, 0.12f, 10, 6, true },    // bridge 0
                  })
{
    mFlipZones  = { { "start", 9, 1 } };   // Turn around near the right side
    mGoalColumn = 2;                       // Flower on the left since the wizard walks in from the right
}
