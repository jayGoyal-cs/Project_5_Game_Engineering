#include "LevelI.h"

// Level 9: Catch the wizard, then drop it past the slime
// Window = { x, y, columns, rows, movable }
// Bridges have to be crossed in this order
// Flip zones, slimes and holes = { window, column, width }
LevelI::LevelI(Vector2 origin, const char *bgHexCode)
    : WindowLevel(origin, bgHexCode, LEVEL_I, LEVEL_J,
                  { 0.04f, 0.06f, 10, 6, false },    // start
                  { 0.72f, 0.70f, 11, 6, false },    // goal
                  {          // bridges
                      { 0.40f, 0.40f, 10, 6, true },    // bridge 0
                      { 0.65f, 0.10f,  9, 6, true },    // bridge 1
                  })
{
    mHoles   = { { "start",   7, 2 },
                 { "bridge1", 5, 2 } };
    mEnemies = { { "goal", 6, 2 } };
}
