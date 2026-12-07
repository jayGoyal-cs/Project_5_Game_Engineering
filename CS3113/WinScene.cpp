#include "WinScene.h"

WinScene::WinScene()
    : Scene{ { 0.0f, 0.0f }, "#000000" }
{}

WinScene::WinScene(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }
{}

WinScene::~WinScene() { shutdown(); }

void WinScene::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    mGameState.playerDied  = false;
    mGameState.player      = nullptr;
    mGameState.map         = nullptr;
    mGameState.goal        = nullptr;
}

void WinScene::update(float deltaTime) {}  // Nothing to update

void WinScene::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    const char *title  = "You won!";
    const char *prompt = "Press ESC to leave";
    DrawText(title,  mOrigin.x - MeasureText(title, 60) / 2,  mOrigin.y - 50, 60, WHITE);
    DrawText(prompt, mOrigin.x - MeasureText(prompt, 24) / 2, mOrigin.y + 30, 24, YELLOW);
}

void WinScene::shutdown() {}
