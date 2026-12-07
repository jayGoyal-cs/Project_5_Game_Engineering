#include "WindowLevel.h"
#include <fstream>
#include <cstdio>

std::string WindowLevel::role    = "start";
bool        WindowLevel::canMove = false;

Sound WindowLevel::hopSound, WindowLevel::flipSound, WindowLevel::fallSound,
      WindowLevel::appearSound, WindowLevel::loseSound, WindowLevel::levelSound;

const std::string IMAGES = "assets/images/";
const std::string AUDIO  = "assets/audio/";

int WindowLevel::bridgeIndex()
{
    if (role.compare(0, 6, "bridge") != 0) return -1;   // Not a bridge
    return std::stoi(role.substr(6));                   // bridge2 gives 2
}

void WindowLevel::loadSounds()
{
    hopSound    = LoadSound((AUDIO + "hop.wav").c_str());
    flipSound   = LoadSound((AUDIO + "flip.wav").c_str());
    fallSound   = LoadSound((AUDIO + "fall.wav").c_str());
    appearSound = LoadSound((AUDIO + "appear.wav").c_str());
    loseSound   = LoadSound((AUDIO + "lose.wav").c_str());
    levelSound  = LoadSound((AUDIO + "level.wav").c_str());
}

void WindowLevel::unloadSounds()
{
    UnloadSound(hopSound);
    UnloadSound(flipSound);
    UnloadSound(fallSound);
    UnloadSound(appearSound);
    UnloadSound(loseSound);
    UnloadSound(levelSound);
}

// Reads where another window is on the screen
static bool readWindowFile(const std::string &windowRole, Rectangle *rect)
{
    std::ifstream file("window_" + windowRole + ".txt");
    Rectangle r;
    if (!(file >> r.x >> r.y >> r.width >> r.height)) return false;
    *rect = r;
    return true;
}

// Saves who has the wizard and where it is
// so the other windows can pick it up
static void writePlayerFile(SceneID level, const std::string &owner, Vector2 desktopPos,
                            Vector2 velocity, int nextBridge, int facing)
{
    std::ofstream file("player.txt");
    file << level << ' ' << owner << ' ' << desktopPos.x << ' ' << desktopPos.y << ' '
         << velocity.x << ' ' << velocity.y << ' ' << nextBridge << ' ' << facing;
}

WindowLevel::WindowLevel(Vector2 origin, const char *bgHexCode, SceneID levelID, SceneID nextSceneID,
                         WindowLayout start, WindowLayout goal, std::vector<WindowLayout> bridges)
    : Scene{ origin, bgHexCode }, mLevelID{ levelID }, mNextSceneID{ nextSceneID },
      mStart{ start }, mGoal{ goal }, mBridges{ bridges }
{}

WindowLevel::~WindowLevel() { shutdown(); }

// Names of every window in this level
std::vector<std::string> WindowLevel::allWindows() const
{
    std::vector<std::string> names = { "start", "goal" };
    for (int i = 0; i < (int)mBridges.size(); i++) names.push_back("bridge" + std::to_string(i));
    return names;
}

// Finds a window the wizard fits inside
// Returns "" if there isn't one
std::string WindowLevel::findWindowAt(Vector2 desktopCentre, bool includeThisWindow) const
{
    Vector2 half = { mGameState.player->getColliderDimensions().x / 2.0f,
                     mGameState.player->getColliderDimensions().y / 2.0f };

    for (const std::string &name : allWindows())
    {
        Rectangle area;
        if ((name == role && !includeThisWindow) || !readWindowFile(name, &area)) continue;

        bool fitsX = desktopCentre.x - half.x >= area.x &&
                     desktopCentre.x + half.x <= area.x + area.width;
        bool fitsY = desktopCentre.y - half.y >= area.y &&
                     desktopCentre.y + half.y <= area.y + area.height + 0.5f;

        if (fitsX && fitsY) return name;
    }
    return "";
}

// Checks if the wizard is in a flip zone
bool WindowLevel::touchingFlipZone() const
{
    Vector2   position = mGameState.player->getPosition();
    Vector2   size     = mGameState.player->getColliderDimensions();
    Rectangle body     = { position.x - size.x / 2.0f, position.y - size.y / 2.0f, size.x, size.y };

    for (const Rectangle &zone : mMyFlipZones)
        if (CheckCollisionRecs(body, zone)) return true;

    return false;
}

// Starts shaking this window
void WindowLevel::startShake()
{
    if (mShakeTimer <= 0.0f) mShakeHome = GetWindowPosition();
    mShakeTimer = SHAKE_TIME;
}

void WindowLevel::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    mGameState.playerDied  = false;
    mGameState.player      = nullptr;
    mGameState.map         = nullptr;
    mGameState.goal        = nullptr;
    mGameState.enemies.clear();
    mMyFlipZones.clear();
    mLastRect    = { -1.0f, -1.0f, -1.0f, -1.0f };
    mHasPlayer   = false;
    mInFlipZone  = false;
    mFalling     = false;
    mNextBridge  = 0;
    mFacing      = 1;
    mStartTimer  = START_DELAY;
    mShakeTimer  = 0.0f;
    mCaught      = false;
    mUnlocked    = false;

    /*
        ----------- THIS WINDOW -----------
    */
    int bridge = bridgeIndex();

    // Hide bridges this level doesn't use
    mUsed = bridge < (int)mBridges.size();
    if (!mUsed)
    {
        canMove = false;
        SetWindowState(FLAG_WINDOW_HIDDEN);
        std::remove(("window_" + role + ".txt").c_str());
        return;
    }

    WindowLayout layout = mStart;
    if (role == "goal") layout = mGoal;
    if (bridge >= 0)    layout = mBridges[bridge];

    canMove = layout.movable;

    // Movable windows and bridges get a bar on top
    mTop = (bridge >= 0 || canMove) ? TITLE_BAR : 0.0f;

    float width  = layout.columns * TILE_SIZE;
    float height = layout.rows * TILE_SIZE + mTop;

    SetWindowSize((int)width, (int)height);
    SetWindowPosition((int)(layout.x * GetMonitorWidth(GetCurrentMonitor())),
                      (int)(layout.y * GetMonitorHeight(GetCurrentMonitor())));
    ClearWindowState(FLAG_WINDOW_HIDDEN);   // Show it once it's in place

    /*
        ----------- MAP -----------
        (two rows of floor, skipping any holes)
    */
    int cols = layout.columns, rows = layout.rows;
    mTiles.assign(cols * rows, 0);

    for (int c = 0; c < cols; c++)
    {
        bool isHole = false;
        for (const Feature &hole : mHoles)
            if (hole.window == role && c >= hole.column && c < hole.column + hole.width)
                isHole = true;

        if (isHole) continue;

        mTiles[(rows - 2) * cols + c] = 1;
        mTiles[(rows - 1) * cols + c] = 2;
    }

    mGameState.map = new Map(
        cols, rows, mTiles.data(),
        (IMAGES + "tiles.png").c_str(),
        TILE_SIZE,
        2, 1,                                            // texture cols & rows
        { width / 2.0f, mTop + rows * TILE_SIZE / 2.0f } // centre of the map
    );

    float floorY = mTop + (rows - 2) * TILE_SIZE;       // Top of the floor

    /*
        ----------- FLIP ZONES -----------
    */
    for (const Feature &zone : mFlipZones)
        if (zone.window == role)
            mMyFlipZones.push_back({ zone.column * TILE_SIZE, mTop,
                                     zone.width * TILE_SIZE, floorY - mTop });

    if (!mMyFlipZones.empty()) mFlipTexture = LoadTexture((IMAGES + "wind_plant.png").c_str());

    // Background hill
    mHillTexture = LoadTexture((IMAGES + "hill.png").c_str());

    /*
        ----------- PROTAGONIST -----------
    */
    std::vector<int> walkFrames;
    for (int i = 0; i < 20; i++) walkFrames.push_back(i);   // frames 0 to 19

    std::map<Direction, std::vector<int>> walkAtlas = {
        { LEFT,  walkFrames },
        { RIGHT, walkFrames },
    };

    mGameState.player = new Entity(
        { TILE_SIZE * 1.5f, floorY - 31.0f },   // position
        { 38.0f, 66.0f },                       // scale
        (IMAGES + "wizard_walk.png").c_str(),
        ATLAS, { 1, 20 }, walkAtlas, PLAYER
    );
    mGameState.player->setColliderDimensions({ 24.0f, 60.0f });
    mGameState.player->setAcceleration({ 0.0f, GRAVITY });
    mGameState.player->setSpeed((int)RUN_SPEED);
    mGameState.player->setFrameSpeed(24);

    // Wizard starts in the start window, the rest wait for it
    mHasPlayer = (role == "start");
    if (mHasPlayer)
    {
        Vector2 windowPos = GetWindowPosition();
        Vector2 position  = mGameState.player->getPosition();
        writePlayerFile(mLevelID, "start", { windowPos.x + position.x, windowPos.y + position.y },
                        { 0.0f, 0.0f }, 0, 1);
    }
    else mGameState.player->deactivate();

    /*
        ----------- ENEMIES -----------
        (slimes use the FLYER AI so they bounce on their own)
    */
    std::vector<int> slimeFrames;
    for (int i = 0; i < 15; i++) slimeFrames.push_back(i);  // frames 0 to 14

    std::map<Direction, std::vector<int>> slimeAtlas = {
        { LEFT,  slimeFrames },
        { RIGHT, slimeFrames },
        { UP,    slimeFrames },
        { DOWN,  slimeFrames },
    };

    for (const Feature &enemy : mEnemies)
    {
        if (enemy.window != role) continue;

        Entity *slime = new Entity(
            { (enemy.column + enemy.width / 2.0f) * TILE_SIZE, (mTop + floorY) / 2.0f },
            { 56.0f, 38.0f },
            (IMAGES + "slime.png").c_str(),
            ATLAS, { 1, 15 }, slimeAtlas, NPC
        );
        slime->setAIType(FLYER);
        slime->setSpeed((int)SLIME_SPEED);
        slime->setColliderDimensions({ 44.0f, 30.0f });
        mGameState.enemies.push_back(slime);
    }

    /*
        ----------- GOAL -----------
    */
    if (role == "goal")
    {
        mShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");

        int column = (mGoalColumn >= 0) ? mGoalColumn : cols - 2;

        mGameState.goal = new Entity(
            { (column + 0.5f) * TILE_SIZE, floorY - 28.0f },
            { 50.0f, 56.0f },
            (IMAGES + "flower.png").c_str(),
            NONE
        );
        mGameState.goal->setColliderDimensions({ 24.0f, 56.0f });
    }
}

void WindowLevel::update(float deltaTime)
{
    if (!mUsed) return;

    // Shake the window around its spot, getting weaker as time runs out
    if (mShakeTimer > 0.0f)
    {
        mShakeTimer -= deltaTime;

        if (mShakeTimer > 0.0f)
        {
            int strength = (int)(SHAKE_STRENGTH * mShakeTimer / SHAKE_TIME);
            SetWindowPosition((int)mShakeHome.x + GetRandomValue(-strength, strength),
                              (int)mShakeHome.y + GetRandomValue(-strength, strength));
        }
        else SetWindowPosition((int)mShakeHome.x, (int)mShakeHome.y);   // Back to its spot
    }

    // Caught by a slime: wait for the shake to finish, then lose
    if (mCaught)
    {
        if (mShakeTimer <= 0.0f) mGameState.nextSceneID = LOSE;
        return;
    }

    Vector2 windowPos = GetWindowPosition();
    float   width     = (float)GetScreenWidth();
    float   height    = (float)GetScreenHeight();
    float   floorY    = height - 2.0f * TILE_SIZE;

    // Tell the other windows where this window is
    Rectangle playArea = { windowPos.x, windowPos.y + mTop, width, floorY - mTop };

    if (playArea.x != mLastRect.x || playArea.y != mLastRect.y ||
        playArea.width != mLastRect.width || playArea.height != mLastRect.height)
    {
        std::ofstream file("window_" + role + ".txt");
        file << playArea.x << ' ' << playArea.y << ' ' << playArea.width << ' ' << playArea.height;
        mLastRect = playArea;
    }

    // Slimes bounce even when the wizard isn't here
    for (Entity *slime : mGameState.enemies)
        slime->update(deltaTime, nullptr, mGameState.map, nullptr, 0);

    // Falling between windows
    // Remembers where the wizard would be and keeps it falling
    // until it fits inside a window
    if (mFalling)
    {
        mFallSpeed += GRAVITY * deltaTime;
        if (mFallSpeed > MAX_FALL_SPEED) mFallSpeed = MAX_FALL_SPEED;
        mFallPosition.y += mFallSpeed * deltaTime;

        std::string landing = findWindowAt(mFallPosition, true);

        if (!landing.empty())
        {
            writePlayerFile(mLevelID, landing, mFallPosition, { 0.0f, mFallSpeed }, mNextBridge, mFacing);
            mFalling = false;
        }
        else if (mFallPosition.y > GetMonitorHeight(GetCurrentMonitor()))
        {
            PlaySound(loseSound);                  // Fell off the screen
            mGameState.nextSceneID = LOSE;
        }
        return;
    }

    // Check if another window handed us the wizard
    if (!mHasPlayer)
    {
        std::ifstream file("player.txt");
        int           level, nextBridge, facing;
        std::string   owner;
        Vector2       position, velocity;

        // If another window is writing the file, try again next frame
        if (!(file >> level >> owner >> position.x >> position.y
                   >> velocity.x >> velocity.y >> nextBridge >> facing)) return;
        if (level != mLevelID) return;

        // Keep track of the order even when the wizard is somewhere else
        // so the goal knows when to stop being grey
        mNextBridge = nextBridge;

        // Shake the goal once when the order is right
        if (role == "goal" && !mUnlocked && mNextBridge == (int)mBridges.size())
        {
            mUnlocked = true;
            startShake();
        }

        if (owner != role) return;

        // It's ours so change its screen position to this window's position
        mHasPlayer = true;
        mGameState.player->activate();
        mGameState.player->setPosition({ position.x - windowPos.x, position.y - windowPos.y });
        mGameState.player->setVelocity(velocity);
        mFacing = facing;
        mStartTimer = 0.0f;   // No countdown when walking in

        // Order rule: a bridge only counts if it's the next one
        mNextBridge = nextBridge;
        int bridge  = bridgeIndex();
        if (bridge >= 0 && mNextBridge == bridge) mNextBridge = bridge + 1;

        // Save it right away so the goal knows
        writePlayerFile(mLevelID, role, position, velocity, mNextBridge, mFacing);

        // Different sound for falling in vs walking in
        PlaySound(velocity.y > 100.0f ? appearSound : hopSound);

        // Don't flip if it walks in already standing in a flip zone
        mInFlipZone = touchingFlipZone();
    }

    Entity *player   = mGameState.player;
    Vector2 position = player->getPosition();
    Vector2 half     = { player->getColliderDimensions().x / 2.0f, player->getColliderDimensions().y / 2.0f };

    // Wizard keeps walking the way it's facing
    // At the edge it moves into another window if it fits, if not it waits
    player->resetMovement();

    // Stand still during the countdown so the player can plan
    if (mStartTimer > 0.0f)
    {
        mStartTimer -= deltaTime;
        player->update(deltaTime, nullptr, mGameState.map, nullptr, 0);
        return;
    }

    bool atRightEdge = mFacing ==  1 && position.x + half.x >= width;
    bool atLeftEdge  = mFacing == -1 && position.x - half.x <= 0.0f;

    if (atRightEdge || atLeftEdge)
    {
        Vector2     desktop = { windowPos.x + position.x, windowPos.y + position.y };
        std::string next    = findWindowAt(desktop, false);

        if (!next.empty())
        {
            writePlayerFile(mLevelID, next, desktop, player->getVelocity(), mNextBridge, mFacing);
            mHasPlayer = false;
            player->deactivate();
            return;
        }

        player->setPosition({ atRightEdge ? width - half.x : half.x, position.y });   // Wait at the wall
    }
    else if (mFacing == 1) player->moveRight();
    else                   player->moveLeft();

    player->update(deltaTime, nullptr, mGameState.map, nullptr, 0);

    // Wind plant turns the wizard around
    bool inFlipZone = touchingFlipZone();
    if (inFlipZone && !mInFlipZone)
    {
        mFacing = -mFacing;
        PlaySound(flipSound);
    }
    mInFlipZone = inFlipZone;

    // Touching a slime loses the level
    for (Entity *slime : mGameState.enemies)
    {
        if (player->collidesWith(slime))
        {
            PlaySound(loseSound);
            mCaught = true;   // Freeze and shake, then lose
            startShake();
            return;
        }
    }

    // Fell through a hole so it starts falling between windows
    position = player->getPosition();
    if (position.y - half.y > height)
    {
        mFalling      = true;
        mFallPosition = { windowPos.x + position.x, windowPos.y + position.y };
        mFallSpeed    = player->getVelocity().y;
        writePlayerFile(mLevelID, "falling", mFallPosition, { 0.0f, mFallSpeed }, mNextBridge, mFacing);

        mHasPlayer = false;
        player->deactivate();
        PlaySound(fallSound);
        return;
    }

    // Reached the flower after crossing the bridges in order
    if (mGameState.goal && player->collidesWith(mGameState.goal) &&
        mNextBridge == (int)mBridges.size())
    {
        PlaySound(levelSound);
        mGameState.nextSceneID = mNextSceneID;   // Next level
    }
}

void WindowLevel::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));
    if (!mUsed) return;

    float floorY = GetScreenHeight() - 2.0f * TILE_SIZE;

    // Goal stays grey until the bridges are crossed in order
    bool notReady = role == "goal" && mNextBridge != (int)mBridges.size();

    // Everything until end() goes through the shader
    // Only the goal window loads it
    mShader.setInt("notReady", notReady ? 1 : 0);
    mShader.begin();

    // Draw the background again so the shader greys it too
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), ColorFromHex(mBGColourHexCode));

    // Background hill
    float hillHeight = (floorY - mTop) * 0.7f;
    DrawTexturePro(mHillTexture, { 0.0f, 0.0f, (float)mHillTexture.width, (float)mHillTexture.height },
                   { 0.0f, floorY - hillHeight, (float)GetScreenWidth(), hillHeight },
                   { 0.0f, 0.0f }, 0.0f, Fade(WHITE, 0.6f));

    // Wind plants
    for (const Rectangle &zone : mMyFlipZones)
    {
        DrawTexturePro(mFlipTexture, { 0.0f, 0.0f, (float)mFlipTexture.width, (float)mFlipTexture.height },
                       { zone.x + zone.width / 2.0f - 24.0f, zone.y + zone.height - 47.0f, 48.0f, 47.0f },
                       { 0.0f, 0.0f }, 0.0f, WHITE);
    }

    mGameState.map->render();
    if (mGameState.goal) mGameState.goal->render();
    for (Entity *slime : mGameState.enemies) slime->render();
    if (mHasPlayer) mGameState.player->render();

    mShader.end();

    // Title bar, blue if it can be dragged and grey if locked
    if (mTop > 0.0f)
    {
        std::string label = (role == "start") ? "Start" : "Goal";
        if (bridgeIndex() >= 0) label = "Bridge " + std::to_string(bridgeIndex());
        if (!canMove)           label += " (locked)";

        DrawRectangle(0, 0, GetScreenWidth(), (int)TITLE_BAR,
                      canMove ? ColorFromHex("#3465A4") : ColorFromHex("#6E6E78"));
        DrawText(label.c_str(), 10, 6, 16, RAYWHITE);
    }

    // Countdown
    if (mHasPlayer && mStartTimer > 0.0f)
        DrawText(TextFormat("%d", (int)mStartTimer + 1), GetScreenWidth() / 2 - 10, (int)mTop + 10, 40, WHITE);

    // Got to the goal in the wrong order
    if (notReady && mHasPlayer)
        DrawText("Wrong order!", 10, (int)mTop + 10, 20, RED);
}

void WindowLevel::shutdown()
{
    delete mGameState.player;
    mGameState.player = nullptr;
    delete mGameState.map;
    mGameState.map = nullptr;
    delete mGameState.goal;
    mGameState.goal = nullptr;

    for (Entity *slime : mGameState.enemies) delete slime;
    mGameState.enemies.clear();

    if (mFlipTexture.id != 0) UnloadTexture(mFlipTexture);
    if (mHillTexture.id != 0) UnloadTexture(mHillTexture);
    mFlipTexture = {};
    mHillTexture = {};

    mShader.unload();
}
