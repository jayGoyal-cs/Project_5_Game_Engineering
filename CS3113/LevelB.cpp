#include "LevelB.h"

// Level 2: Two bridges and the goal is up high
// Window = { x, y, columns, rows, movable }
// Bridges have to be crossed in this order
LevelB::LevelB(Vector2 origin, const char *bgHexCode)
    : WindowLevel(origin, bgHexCode, LEVEL_B, LEVEL_C,
                  { 0.03f, 0.55f, 10, 6, false },    // start
                  { 0.75f, 0.15f, 10, 6, false },    // goal
                  {          // bridges
                      { 0.55f, 0.65f,  8, 6, true  },    // bridge 0
                      { 0.25f, 0.10f,  8, 6, true  },    // bridge 1
                  })
{}
