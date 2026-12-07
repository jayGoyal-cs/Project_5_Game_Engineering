#include "CS3113/LevelA.h"
#include "CS3113/LevelB.h"
#include "CS3113/LevelC.h"
#include "CS3113/LevelD.h"
#include "CS3113/LevelE.h"
#include "CS3113/LevelF.h"
#include "CS3113/LevelG.h"
#include "CS3113/LevelH.h"
#include "CS3113/LevelI.h"
#include "CS3113/LevelJ.h"
#include "CS3113/Menu.h"
#include "CS3113/WinScene.h"
#include "CS3113/LoseScene.h"
#include <fstream>
#include <cstdlib>
#include <cstdio>

// Global Constants
constexpr int SCREEN_WIDTH  = 640,    // Size of the menu and win screens
              SCREEN_HEIGHT = 360,
              FPS           = 120;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

// Global Variables
AppStatus gAppStatus       = RUNNING;
float     gPreviousTicks   = 0.0f,
          gTimeAccumulator = 0.0f;

Scene                     *gCurrentScene   = nullptr;
SceneID                    gCurrentSceneID = MENU;
std::map<SceneID, Scene *> gLevels         = {};

bool    gDragging   = false;              // Is a window being dragged
Vector2 gDragOffset = { 0.0f, 0.0f };     // Where the bar got grabbed

SceneID gLastLevel  = LEVEL_A;            // Level to retry after losing

// Music only plays in the start window
// so it doesn't play 5 times at once
Music gMusic[3];                          // Mossy Morning, Windy Path, Deep Grove
int   gCurrentTrack = -1;
Sound gStartSound, gWinSound;

// Function Declarations
bool isLevel(SceneID id);
int  musicForScene(SceneID id);
void switchToScene(SceneID id);
void initialise();
void processInput();
void update();
void render();
void shutdown();

bool isLevel(SceneID id)
{
    return id >= LEVEL_A && id <= LEVEL_J;
}

// Picks the music for each scene
int musicForScene(SceneID id)
{
    if (id >= LEVEL_H && id <= LEVEL_J) return 2;   // Levels 8-10
    if (id >= LEVEL_D && id <= LEVEL_G) return 1;   // Levels 4-7
    return 0;                                       // Menu, levels 1-3, win and lose
}

void switchToScene(SceneID id)
{
    if (gCurrentScene) gCurrentScene->shutdown();

    gDragging = false;   // Stop dragging when the scene changes

    gCurrentSceneID = id;
    gCurrentScene   = gLevels[id];

    // Levels set their own window size
    if (!isLevel(id)) SetWindowSize(SCREEN_WIDTH, SCREEN_HEIGHT);

    gCurrentScene->initialise();

    if (isLevel(id)) gLastLevel = id;

    // music and the win jingle
    if (WindowLevel::role == "start")
    {
        int track = musicForScene(id);
        if (track != gCurrentTrack)
        {
            if (gCurrentTrack >= 0) StopMusicStream(gMusic[gCurrentTrack]);
            PlayMusicStream(gMusic[track]);
            gCurrentTrack = track;
        }
        if (id == WIN) PlaySound(gWinSound);
    }

    // Tell the other windows which scene we are on
    std::ofstream file("scene.txt");
    file << id;
}

void initialise()
{
    // No Windows title bars
    //Had to search this up
    // Goal and bridge windows start hidden
    // until their level puts them in place
    if (WindowLevel::role == "start") SetConfigFlags(FLAG_WINDOW_UNDECORATED);
    else                              SetConfigFlags(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_HIDDEN);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, ("Window Runner - " + WindowLevel::role).c_str());

    InitAudioDevice();
    WindowLevel::loadSounds();

    if (WindowLevel::role == "start")
    {
        gMusic[0]   = LoadMusicStream("assets/audio/music_morning.wav");
        gMusic[1]   = LoadMusicStream("assets/audio/music_wind.wav");
        gMusic[2]   = LoadMusicStream("assets/audio/music_grove.wav");
        gStartSound = LoadSound("assets/audio/start.wav");
        gWinSound   = LoadSound("assets/audio/win.wav");
    }

    gLevels[MENU]    = new Menu(ORIGIN, "#0F2419");
    gLevels[LEVEL_A] = new LevelA(ORIGIN, "#2F5D46");
    gLevels[LEVEL_B] = new LevelB(ORIGIN, "#2C5A4A");
    gLevels[LEVEL_C] = new LevelC(ORIGIN, "#345E43");
    gLevels[LEVEL_D] = new LevelD(ORIGIN, "#2A5257");
    gLevels[LEVEL_E] = new LevelE(ORIGIN, "#284E55");
    gLevels[LEVEL_F] = new LevelF(ORIGIN, "#3B4F2E");
    gLevels[LEVEL_G] = new LevelG(ORIGIN, "#374A2A");
    gLevels[LEVEL_H] = new LevelH(ORIGIN, "#1F3D3A");
    gLevels[LEVEL_I] = new LevelI(ORIGIN, "#1C3835");
    gLevels[LEVEL_J] = new LevelJ(ORIGIN, "#2A2E1E");
    gLevels[WIN]     = new WinScene(ORIGIN, "#1E5631");
    gLevels[LOSE]    = new LoseScene(ORIGIN, "#3B1F14");

    if (WindowLevel::role == "start")
    {
        std::remove("quit.txt");   // Delete the quit file from last time
        switchToScene(MENU);
    }
    else
    {
        // Goal and bridges join the scene the start window is on
        std::ifstream file("scene.txt");
        int id = LEVEL_A;
        file >> id;
        switchToScene(static_cast<SceneID>(id));
    }

    SetTargetFPS(FPS);
}

void processInput()
{
    // Close if ESC is pressed or another window closed
    if (WindowShouldClose() || std::ifstream("quit.txt")) gAppStatus = TERMINATED;

    // Menu: ENTER starts the game and opens the other windows
    if (gCurrentSceneID == MENU)
    {
        if (IsKeyPressed(KEY_ENTER))
        {
            PlaySound(gStartSound);
            switchToScene(LEVEL_A);

            // Opens the other windows without waiting for them
            // Also had to search this up
            // One window per bridge, extra ones get hidden
            // All in one command so only one command prompt pops up
            std::string command = "start \"\" raylib_app.exe goal";
            for (int i = 0; i < WindowLevel::MAX_BRIDGES; i++)
                command += " & start \"\" raylib_app.exe bridge" + std::to_string(i);
            std::system(command.c_str());
        }
        return;
    }

    // Lose screen: ENTER retries the level
    if (gCurrentSceneID == LOSE)
    {
        if (IsKeyPressed(KEY_ENTER)) switchToScene(gLastLevel);
        return;
    }

    if (!isLevel(gCurrentSceneID)) return;

    // R restarts the level
    if (IsKeyPressed(KEY_R)) switchToScene(LOSE);

    // Dragging the window by its bar
    if (WindowLevel::canMove)   // Only movable windows
    {
        Vector2 mouse = GetMousePosition();   // Mouse position inside the window

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && mouse.y < WindowLevel::TITLE_BAR)
        {
            gDragging   = true;
            gDragOffset = mouse;
        }
        // Stop dragging once the mouse is let go
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) gDragging = false;

        // Move the window with the mouse
        if (gDragging)
        {
            Vector2 position = GetWindowPosition();
            SetWindowPosition((int)(position.x + mouse.x - gDragOffset.x),
                              (int)(position.y + mouse.y - gDragOffset.y));
        }
    }
}

void update()
{
    // Keep the music playing
    if (gCurrentTrack >= 0) UpdateMusicStream(gMusic[gCurrentTrack]);

    // Switch scenes if another window did
    std::ifstream sceneFile("scene.txt");
    int id;
    if (sceneFile >> id && id != gCurrentSceneID) switchToScene(static_cast<SceneID>(id));

    // Delta time
    float ticks     = static_cast<float>(GetTime());
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    // Fixed timestep
    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);
        deltaTime -= FIXED_TIMESTEP;

        if (gCurrentScene->getState().nextSceneID != NO_SCENE) break;
    }

    gTimeAccumulator = deltaTime;
}

void render()
{
    BeginDrawing();

    gCurrentScene->render();

    EndDrawing();
}

void shutdown()
{
    // Tell the other windows to close too
    std::ofstream("quit.txt") << "quit";

    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;

    gLevels.clear();

    if (WindowLevel::role == "start")
    {
        for (int i = 0; i < 3; i++) UnloadMusicStream(gMusic[i]);
        UnloadSound(gStartSound);
        UnloadSound(gWinSound);
    }
    WindowLevel::unloadSounds();
    CloseAudioDevice();

    CloseWindow();
}

int main(int argc, char *argv[])
{
    if (argc > 1) WindowLevel::role = argv[1];   // goal, bridge0, bridge1... no name means start

    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();

        GameState state = gCurrentScene->getState();
        if (state.nextSceneID != NO_SCENE) switchToScene(state.nextSceneID);

        render();
    }

    shutdown();

    return 0;
}
