#include "LevelA.h"

// Level 1: One bridge, carry the wizard across the gap
// Window = { x, y, columns, rows, movable }
// Bridges have to be crossed in this order
LevelA::LevelA(Vector2 origin, const char *bgHexCode)
    : WindowLevel(origin, bgHexCode, LEVEL_A, LEVEL_B,
                  { 0.05f, 0.50f, 12, 7, false },    // start
                  { 0.70f, 0.50f, 12, 7, false },    // goal
                  {          // bridges
                      { 0.40f, 0.10f, 14, 7, true  },    // bridge 0
                  })
{}
