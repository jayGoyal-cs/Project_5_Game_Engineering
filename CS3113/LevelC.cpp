#include "LevelC.h"

// Level 3: Three small bridges, bridge 1 is locked
// Window = { x, y, columns, rows, movable }
// Bridges have to be crossed in this order
LevelC::LevelC(Vector2 origin, const char *bgHexCode)
    : WindowLevel(origin, bgHexCode, LEVEL_C, LEVEL_D,
                  { 0.02f, 0.12f, 9, 6, false },    // start
                  { 0.78f, 0.70f, 9, 6, false },    // goal
                  {          // bridges
                      { 0.60f, 0.40f,  6, 5, true  },    // bridge 0
                      { 0.42f, 0.42f,  6, 5, false },    // bridge 1 (locked)
                      { 0.40f, 0.08f,  6, 5, true  },    // bridge 2
                  })
{}
