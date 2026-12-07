#ifndef WINDOWLEVEL_H
#define WINDOWLEVEL_H

#include "Scene.h"
#include "ShaderProgram.h"

/*
    Every window runs its own copy of the level
    Each LevelX only says where the windows go and what's in them
    The windows talk to each other through text files
*/

// Where a window goes in a level
struct WindowLayout
{
    float x, y;          // Top left corner, as a fraction of the screen
    int   columns, rows; // Size in tiles
    bool  movable;       // Can the player drag it
};

// Something inside a window (flip zone, slime or hole)
struct Feature
{
    std::string window;  // which window: "start", "goal", "bridge#""
    int         column;  // First column it covers
    int         width;   // How many columns wide
};

class WindowLevel : public Scene
{
protected:
    // Set by each level
    SceneID                   mLevelID;           // This level
    SceneID                   mNextSceneID;       // Where to go after this level
    WindowLayout              mStart;
    WindowLayout              mGoal;
    std::vector<WindowLayout> mBridges;           
    std::vector<Feature>      mFlipZones;         
    std::vector<Feature>      mEnemies;           
    std::vector<Feature>      mHoles;             // No floor here
    int                       mGoalColumn = -1;   // Flower column (-1 means near the right)

    // ----- specific windows, while the level is running -----
    std::vector<unsigned int> mTiles;             // Map data
    std::vector<Rectangle>    mMyFlipZones;       // Flip zones in this window
    Texture2D                 mFlipTexture = {};  // Wind plant
    Texture2D                 mHillTexture = {};  // Background hill
    ShaderProgram             mShader;            // Greys out the goal
    bool                      mUsed        = true;  // False if this level doesn't use this bridge
    bool                      mHasPlayer   = false; // Is the wizard in this window
    bool                      mInFlipZone  = false; // Was it in a flip zone last frame
    int                       mNextBridge  = 0;     // Next bridge the wizard needs
    int                       mFacing      = 1;     // 1 is right, -1 is left
    float                     mStartTimer  = 0.0f;  // Countdown at the start
    float                     mTop         = 0.0f;  // Height of the bar on top
    Rectangle                 mLastRect    = { -1.0f, -1.0f, -1.0f, -1.0f };

    // Falling between windows
    bool    mFalling      = false;            // Is the wizard falling
    Vector2 mFallPosition = { 0.0f, 0.0f };   // Where it would be on the screen
    float   mFallSpeed    = 0.0f;

    // Window shake
    float   mShakeTimer   = 0.0f;             // Time left shaking
    Vector2 mShakeHome    = { 0.0f, 0.0f };   // Where the window goes back to
    bool    mCaught       = false;            // Wizard touched a slime
    bool    mUnlocked     = false;            // Goal already shook for the right order

    std::vector<std::string> allWindows() const;    // Names of every window
    std::string findWindowAt(Vector2 desktopCentre, bool includeThisWindow) const;
    bool touchingFlipZone() const;
    void startShake();

public:
    static constexpr float TILE_SIZE      = 32.0f,
                           TITLE_BAR      = 28.0f,
                           GRAVITY        = 981.0f,
                           RUN_SPEED      = 150.0f,
                           SLIME_SPEED    = 90.0f,
                           MAX_FALL_SPEED = 600.0f,
                           START_DELAY    = 3.0f,  // Countdown length
                           SHAKE_TIME     = 0.5f,  // How long the window shakes
                           SHAKE_STRENGTH = 10.0f; // How far it moves in pixels
    static constexpr int   MAX_BRIDGES    = 3;    // Bridge windows main.cpp opens

    static std::string role;    // Which window this is
    static bool        canMove; // Can this window be dragged
    static int bridgeIndex();   // Bridge number, -1 if not a bridge

    // Sound effects shared by every level
    static Sound hopSound, flipSound, fallSound, appearSound, loseSound, levelSound;
    static void loadSounds();
    static void unloadSounds();

    WindowLevel(Vector2 origin, const char *bgHexCode, SceneID levelID, SceneID nextSceneID,
                WindowLayout start, WindowLayout goal, std::vector<WindowLayout> bridges);
    ~WindowLevel();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif // WINDOWLEVEL_H
