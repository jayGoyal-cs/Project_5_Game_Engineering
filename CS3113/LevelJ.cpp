#include "LevelJ.h"

// Level 10: Everything together
// Window = { x, y, columns, rows, movable }
// Bridges have to be crossed in this order
// Flip zones, slimes and holes = { window, column, width }
LevelJ::LevelJ(Vector2 origin, const char *bgHexCode)
    : WindowLevel(origin, bgHexCode, LEVEL_J, WIN,
                  { 0.03f, 0.55f, 10, 6, false },    // start
                  { 0.74f, 0.70f, 10, 6, false },    // goal
                  {          // bridges
                      { 0.30f, 0.62f, 10, 6, true },    // bridge 0
                      { 0.55f, 0.10f, 10, 6, true },    // bridge 1
                      { 0.05f, 0.10f, 10, 6, true },    // bridge 2
                  })
{
    mEnemies   = { { "bridge0", 3, 2 },
                   { "goal",    5, 2 } };
    mHoles     = { { "bridge0", 7, 2 } };     // Drop from bridge 0 into bridge 1
    mFlipZones = { { "bridge1", 7, 1 },       // Bridge 1 turns it left
                   { "bridge2", 2, 1 } };     // Bridge 2 turns it right again
}
