#include "Menu.h"

Menu::Menu()
    : Scene{ { 0.0f, 0.0f }, "#000000" }
{}

Menu::Menu(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }
{}

Menu::~Menu() { shutdown(); }

void Menu::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    mGameState.playerDied  = false;
    mGameState.player      = nullptr;
    mGameState.map         = nullptr;
    mGameState.goal        = nullptr;
}

void Menu::update(float deltaTime) {}  // Enter key is in main.cpp

void Menu::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    // Game name
    const char *title = "World puzzler";
    DrawText(title, mOrigin.x - MeasureText(title, 50) / 2, 40, 50, WHITE);

    // Instructions, one line at a time since DrawText doesn't wrap
    const char *lines[] = {
        "Each window has a number.",
        "Drag the windows so the wizard can travel",
        "between them in order: 0, 1, 2...",
        "Reach the blue flower. Avoid slimes!",
        "R = restart the level",
    };

    for (int i = 0; i < 5; i++)
        DrawText(lines[i], mOrigin.x - MeasureText(lines[i], 20) / 2, 115 + i * 30, 20, LIGHTGRAY);

    // Start prompt
    const char *start = "Press ENTER to start";
    DrawText(start, mOrigin.x - MeasureText(start, 30) / 2, 290, 30, YELLOW);
}

void Menu::shutdown() {}
