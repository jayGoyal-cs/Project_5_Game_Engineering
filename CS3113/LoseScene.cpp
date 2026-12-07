#include "LoseScene.h"

LoseScene::LoseScene()
    : Scene{ { 0.0f, 0.0f }, "#000000" }
{}

LoseScene::LoseScene(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }
{}

LoseScene::~LoseScene() { shutdown(); }

void LoseScene::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    mGameState.playerDied  = false;
    mGameState.player      = nullptr;
    mGameState.map         = nullptr;
    mGameState.goal        = nullptr;
}

void LoseScene::update(float deltaTime) {}  // Enter key is in main.cpp

void LoseScene::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    const char *title  = "You Lose";
    const char *prompt = "Press ENTER to try again";
    DrawText(title,  mOrigin.x - MeasureText(title, 60) / 2,  mOrigin.y - 60, 60, WHITE);
    DrawText(prompt, mOrigin.x - MeasureText(prompt, 24) / 2, mOrigin.y + 30, 24, YELLOW);
}

void LoseScene::shutdown() {}
