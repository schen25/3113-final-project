#include "LevelB.h"

LevelB::LevelB()                                      : Scene{ {},     nullptr   } {}
LevelB::LevelB(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

LevelB::~LevelB() { shutdown(); }

void LevelB::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgm = LoadMusicStream("assets/MapleLeafRag.mp3");
    SetMusicVolume(mGameState.bgm, 0.33f);
    PlayMusicStream(mGameState.bgm);

    mGameState.collectSound = LoadSound("assets/collect.wav"); // from https://opengameart.org/content/plingy-coin
    mGameState.walkSound = LoadSound("assets/walkingSound.mp3"); // from https://pixabay.com/sound-effects/film-special-effects-footstep-1-83098/
    mGameState.crushSound = LoadSound("assets/hitNoise.wav");

    /* ----------- MAP ----------- */
    mGameState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,   // map grid cols & rows
        (unsigned int *) mLevelData, // grid data
        "assets/map2.png",   // texture filepath
        TILE_DIMENSION,              // tile size
        3, 11,                        // texture cols & rows
        mOrigin                      // in-game origin
    );

    /* ----------- PROTAGONIST ----------- */
    std::map<Direction, std::vector<int>> playerAnimationAtlas = {
        { DOWN,  {  0,  4,  8 }},
        { LEFT,  {  3,  7, 11 }},
        { UP,    {  2,  6, 10 }},
        { RIGHT, {  1,  5, 13 }}
    };

    float sizeRatio = 48.0f / 48.0f;

    mGameState.player = new Entity(
        { mOrigin.x - (LEVEL_WIDTH / 2.0f - 2.0f)*TILE_DIMENSION, mOrigin.y + (LEVEL_HEIGHT / 2.0f - 2.0f)*TILE_DIMENSION},  // position
        { 70.0f * sizeRatio, 70.0f },                // scale
        "assets/playerSprite.png",                   // texture file address
        ATLAS,                                       // single image or atlas?
        { 3, 4 },                                    // atlas dimensions
        playerAnimationAtlas,                        // actual atlas
        PLAYER                                       // entity type
    );

    mGameState.player->setColliderDimensions({
        mGameState.player->getScale().x / 1.5f,
        mGameState.player->getScale().y
    });

    /* ============ COLLIDABLE ENTITIES ============ */
    /* ----------- MOVABLE CRATE ----------- */
    mGameState.crate = new Entity(
        { mOrigin.x - 3.0f*TILE_DIMENSION, mOrigin.y - 0.5f*TILE_DIMENSION},                // position
        { TILE_DIMENSION, TILE_DIMENSION},      // scale
        "assets/crate.png",                     // texture file address
        CRATE                                   // entity type
    );

    mGameState.collidables.push_back(mGameState.crate);

    /* ----------- NPC ----------- */
    std::map<Direction, std::vector<int>> npcAnimationAtlas = {
        { DOWN,  {  0   }},
        { LEFT,  {  3   }},
        { UP,    {  2   }},
        { RIGHT, {  1   }}
    };

    mGameState.npc = new Entity(
        { mOrigin.x + (LEVEL_WIDTH / 2.0f - 4.0f)*TILE_DIMENSION, mOrigin.y + (LEVEL_HEIGHT / 2.0f - 1.5f)*TILE_DIMENSION},  // position
        { 70.0f * sizeRatio, 70.0f },             // scale
        "assets/npcSprite.png",                   // texture file address
        ATLAS,                                    // single image or atlas?
        { 3, 4 },                                 // atlas dimensions
        npcAnimationAtlas,                          // actual atlas
        NPC,                                       // entity type
        DOWN                                        // first atlas
    );

    mGameState.npc->setColliderDimensions({
        mGameState.npc->getScale().x / 1.75f,
        mGameState.npc->getScale().y / 1.1f
    });

    mGameState.npc->setAIType(INTERLOCUTOR);
    mGameState.npc->setAIState(IDLE);

    mGameState.collidables.push_back(mGameState.npc); // add to collidable entities

    
    /* ----------- KEY ------------------- */
    sizeRatio = 48.0f / 64.0f;

    mGameState.yellowKey = new Entity(
        { mOrigin.x + (LEVEL_WIDTH / 2.0f - 4.0f)*TILE_DIMENSION, mOrigin.y + (LEVEL_HEIGHT / 2.0f - 3.5f)*TILE_DIMENSION},  // position
        { 75.0f * sizeRatio, 75.0f },            // scale
        "assets/yellowKey.png", // texture file address
        LEVEL_2_KEY            // entity type
    );

    mGameState.yellowKey->setColliderDimensions({
        mGameState.yellowKey->getScale().x / 1.5f,
        mGameState.yellowKey->getScale().y / 3.0f
    });


    mGameState.yellowKey -> deactivate();
    mGameState.collidables.push_back(mGameState.yellowKey);

    /* ----------- CAT ----------- */
    std::map<Direction, std::vector<int>> catAnimationAtlas = {
        { DOWN,  { 44, 45, 46, 47}},
        { LEFT,  { 77, 78, 79, 80, 81, 82, 83, 84}},
        { UP,    { 55, 56, 57, 58}},
        { RIGHT, { 66, 67, 68, 69, 70, 71, 72, 73}},
        { SLEEP, { 176, 177}},
    };

    mGameState.cat = new Entity(
        { mOrigin.x + (LEVEL_WIDTH / 2.0f - 4.0f)*TILE_DIMENSION, mOrigin.y + (LEVEL_HEIGHT / 2.0f - 3.5f)*TILE_DIMENSION},  // position
        { 100.0f, 100.0f },                       // scale
        "assets/cat.png",                   // from https://last-tick.itch.io/animated-pixel-kittens-cats-32x32
        ATLAS,                                    // single image or atlas?
        { 53, 11 },                                 // atlas dimensions
        catAnimationAtlas,                          // actual atlas
        CAT,                                       // entity type
        SLEEP                                        // first atlas
    );

    mGameState.cat->setColliderDimensions({
        mGameState.cat->getScale().x / 2.0f,
        mGameState.cat->getScale().y / 3.0f
    });

    mGameState.cat->setAIType(IDLER);
    mGameState.cat->setAIState(IDLE);

    mGameState.cat->setSpeed(mGameState.player->getSpeed()/1.5f);

    mGameState.collidables.push_back(mGameState.cat); // add to collidable entities

    /* ----------- FISH CRATE ----------- */
    // fish crate is last so we can easily remove it from our vector when we need to
    std::map<Direction, std::vector<int>> fishCrateAnimationAtlas = {
        { FISH1, {  0   }},
        { FISH2, {  1   }},
        { FISH3, {  2   }},
        { FISH4, {  3   }},
        { FISH5, {  4   }}
    };

    mGameState.fishCrate = new Entity(
        { mOrigin.x + 4.0f*TILE_DIMENSION, mOrigin.y - 0.5f*TILE_DIMENSION}, // position
        { TILE_DIMENSION, TILE_DIMENSION },             // scale
        "assets/cratetoBreak.png",                   // texture file address
        ATLAS,                                    // single image or atlas?
        { 1, 5 },                                 // atlas dimensions
        fishCrateAnimationAtlas,                          // actual atlas
        FISH_CRATE,                                       // entity type
        FISH1                                        // first atlas
    );

    mGameState.collidables.push_back(mGameState.fishCrate);

    /* ----------- DIALOGUE BOX ----------- */
    mGameState.dialogueBox = new Entity(
        { mGameState.npc->getPosition().x, mGameState.npc->getPosition().y},  // position
        { 1000, 600 },            // scale
        "assets/dialogueBox.png", // texture file address
        DIALOGUE_BOX            // entity type
    );

    mGameState.dialogueBox -> deactivate();
}

void LevelB::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);
    if (fabs(mGameState.player->getMovement().x) > 0.0f ||
        fabs(mGameState.player->getMovement().y) > 0.0f){
        if (!IsSoundPlaying(mGameState.walkSound)) PlaySound(mGameState.walkSound);
    }

    mGameState.player->update(
        deltaTime,      // delta time / fixed timestep
        nullptr,        // player
        mGameState.map, // map
        mGameState.collidables
    );

    mGameState.npc->update(
        deltaTime,
        mGameState.player,
        mGameState.map,
        nullptr,
        0
    );

    mGameState.cat->update(
        deltaTime,
        mGameState.player,
        mGameState.map,
        nullptr,
        0
    );

    mGameState.fishCrate->update(
        deltaTime,
        mGameState.player,
        mGameState.map,
        nullptr,
        0
    );

    mGameState.crate->update(
        deltaTime,
        mGameState.player,
        mGameState.map,
        nullptr,
        0
    );

    if (mGameState.fishCrate->getAIType() == LERPER &&
        !mGameState.claimedFish){
            mGameState.claimedFish = true;
            mGameState.collidables.pop_back();
            mGameState.cat->setAIType(FOLLOWER);
    }

    if (mGameState.cat->getAIType() == FOLLOWER
        && !mGameState.appearedYellowKey){
        mGameState.yellowKey->activate();
        mGameState.appearedYellowKey = true;
    }

    if (mGameState.cat->getAIType() == FOLLOWER
        && mGameState.appearedYellowKey
        && !mGameState.claimedYellowKey){
        if (!(mGameState.yellowKey->isActive())){
            mGameState.claimedYellowKey = true;
            PlaySound(mGameState.collectSound);
            mGameState.fishCrate->deactivate();
            mGameState.cat->setAIType(IDLER);
            mGameState.cat->setAIState(IDLE);
            // mGameState.cat->setDirection(SLEEP);
            mGameState.cat->setCurrentFrameIndex(0);
        }
    }

    if (mGameState.crate -> getPosition().x <= mOrigin.x - 4.9f*TILE_DIMENSION){
        mGameState.kickedCrate = true;
    }

    if (mGameState.kickedCrate && mGameState.claimedYellowKey){
        mLevelData[6*LEVEL_WIDTH + 6] = 19;
        if (mGameState.player->isCollidingOpenDoor()){
            mGameState.nextSceneID = LEVEL_C;
        }
    }

    if (mGameState.player->getVelocity().x == 0 &&
        mGameState.player->getVelocity().y == 0){
        mGameState.player->setCurrentFrameIndex(0);
    }
    if (mGameState.cat->getVelocity().x == 0 &&
        mGameState.cat->getVelocity().y == 0){
        mGameState.cat->setCurrentFrameIndex(0);
    }
}

void LevelB::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.map->render();
    // mGameState.npc->render();
    mGameState.player->render();
    mGameState.fishCrate->render();
    mGameState.dialogueBox->render();
    mGameState.yellowKey->render();

    for (int i = 0; i < mGameState.collidables.size(); i++){ 
        mGameState.collidables[i]->render();
    }

    if (mGameState.dialogueBox->isActive()){
        Vector2 dialogueBoxPosition = mGameState.dialogueBox->getPosition();

        DrawText("That cat keeps eating my fish. :(", 
            dialogueBoxPosition.x - SCREEN_WIDTH/2.0f+ 70.0f,
            dialogueBoxPosition.y+SCREEN_HEIGHT/2.0f-150.0f,
            20,
            ColorFromHex("#100e0e")
        );

        DrawText("Press ENTER to close this message.",
            dialogueBoxPosition.x-SCREEN_WIDTH/2.0f+ 70.0f,
            dialogueBoxPosition.y+SCREEN_HEIGHT/2.0f-80.0f,
            20,
            ColorFromHex("#7f6060")
        );
    }
    
}

void LevelB::processInput(){
    mGameState.player->resetMovement();
    mGameState.cat->resetMovement();
    Vector2 mousePosition = GetMousePosition();

    if (!(mGameState.dialogueBox->isActive())){
        if      (IsKeyDown(KEY_A)) mGameState.player->moveLeft();
        else if (IsKeyDown(KEY_D)) mGameState.player->moveRight();
        else if (IsKeyDown(KEY_W)) mGameState.player->moveUp();
        else if (IsKeyDown(KEY_S)) mGameState.player->moveDown();
    }

    if (GetLength(mGameState.player->getMovement()) > 1.0f) 
        mGameState.player->normaliseMovement();
    
    if (IsKeyPressed(KEY_E)){ // talk to NPC
        if (mGameState.npc->getAIState() == WAITING && 
            !mGameState.dialogueBox->isActive()){
            mGameState.dialogueBox->activate();
        }
    }
    
    if (IsKeyPressed(KEY_ENTER)){ // exit dialogue
        if (mGameState.dialogueBox->isActive()){
            mGameState.dialogueBox->deactivate();
        }
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        if (!mGameState.dialogueBox->isActive()){
            // currently outside closeup view
            // get absolute mouse position based on whole map
            mousePosition.x -= mOrigin.x - mGameState.player->getPosition().x;
            mousePosition.y -= mOrigin.y - mGameState.player->getPosition().y;
        }

        Vector2 fishCratePos = mGameState.fishCrate->getPosition();

        // clicking on the fish crate (if not broken yet)
        if (mGameState.fishCrate->getDirection() != FISH5 &&
            mousePosition.x >= fishCratePos.x - TILE_DIMENSION/2.0f && mousePosition.x <= fishCratePos.x + TILE_DIMENSION/2.0f && 
            mousePosition.y >= fishCratePos.y - TILE_DIMENSION/2.0f && mousePosition.y <= fishCratePos.y + TILE_DIMENSION/2.0f){

            Direction fishCrateDir = mGameState.fishCrate->getDirection();
            Direction newFishCrateDir = static_cast<Direction>(fishCrateDir + 1);
            mGameState.fishCrate->setDirection(newFishCrateDir);
            PlaySound(mGameState.crushSound);
            if (newFishCrateDir == FISH5){ // set collider dimensions
                    mGameState.fishCrate->setColliderDimensions({
                        mGameState.fishCrate->getScale().x / 2.0f,
                        mGameState.fishCrate->getScale().y / 2.0f
                    });
            }
        }
    }

}

void LevelB::shutdown()
{

    delete mGameState.player;
    mGameState.player = nullptr;
    delete mGameState.npc;
    mGameState.npc = nullptr;
    delete mGameState.map;
    mGameState.map = nullptr;
    delete mGameState.painting;
    mGameState.painting = nullptr;
    delete mGameState.dialogueBox;
    mGameState.dialogueBox = nullptr;

    delete mGameState.shelfAtoG;
    mGameState.shelfAtoG = nullptr;
    delete mGameState.shelfHtoM;
    mGameState.shelfHtoM = nullptr;
    delete mGameState.shelfNtoS;
    mGameState.shelfNtoS = nullptr;
    delete mGameState.shelfTtoZ;
    mGameState.shelfTtoZ = nullptr;

    delete mGameState.shelfX;
    mGameState.shelfX = nullptr;

    delete mGameState.openBook;
    mGameState.openBook = nullptr;
    delete mGameState.openBookX;
    mGameState.openBookX = nullptr;

    delete mGameState.redKey;
    mGameState.redKey = nullptr;
    delete mGameState.yellowKey;
    mGameState.yellowKey = nullptr;
    delete mGameState.greenKey;
    mGameState.greenKey = nullptr;
    delete mGameState.blueKey;
    mGameState.blueKey = nullptr;

    delete mGameState.fishCrate;
    mGameState.fishCrate = nullptr;
    delete mGameState.cat;
    mGameState.cat = nullptr;
    delete mGameState.crate;
    mGameState.crate = nullptr;

    mGameState.closeupShelfAtoG = false;
    mGameState.closeupShelfHtoM = false;
    mGameState.closeupShelfNtoS = false;
    mGameState.closeupShelfTtoZ = false;
    mGameState.closeupOpenBook = false;
    mGameState.claimedRedKey = false;
    mGameState.claimedYellowKey = false;
    mGameState.claimedGreenKey = false;
    mGameState.claimedBlueKey = false;
    mGameState.claimedFish = false;
    mGameState.appearedYellowKey = false;
    mGameState.kickedCrate = false;

    // for (size_t i = 0; i < mGameState.collidables.size(); i++){
    //     delete mGameState.collidables[i];
    // }
    mGameState.collidables.clear();


    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
    UnloadSound(mGameState.collectSound);
    mGameState.collectSound = {};
    // UnloadSound(mGameState.pageSound);
    // mGameState.pageSound = {};
    UnloadSound(mGameState.crushSound);
    mGameState.crushSound = {};
    UnloadSound(mGameState.walkSound);
    mGameState.walkSound = {};
}
