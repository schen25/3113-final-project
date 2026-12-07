#include "LevelC.h"

LevelC::LevelC()                                      : Scene{ {},     nullptr   } {}
LevelC::LevelC(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

LevelC::~LevelC() { shutdown(); }

void LevelC::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgm = LoadMusicStream("assets/MapleLeafRag.mp3");
    SetMusicVolume(mGameState.bgm, 0.33f);
    PlayMusicStream(mGameState.bgm);

    mGameState.collectSound = LoadSound("assets/collect.wav"); // from https://opengameart.org/content/plingy-coin
    mGameState.walkSound = LoadSound("assets/walkingSound.mp3"); // from https://pixabay.com/sound-effects/film-special-effects-footstep-1-83098/

    /* ----------- MAP ----------- */
    mGameState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,   // map grid cols & rows
        (unsigned int *) mLevelData, // grid data
        "assets/map3.png",   // texture filepath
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
    /* ---------- WEBS ----------- */
    for (int i = 0; i < NUM_WEBS; i++){
        mGameState.collidables.push_back(new Entity(
            {mOrigin.x, mOrigin.y},
            { TILE_DIMENSION, TILE_DIMENSION},
            "assets/web.png",
            WEB
        ));
    };

    for (int i = 0; i < 4; i++){
        mGameState.collidables[i]->setPosition({mOrigin.x - 3.0f*TILE_DIMENSION, mOrigin.y - 3.5f*TILE_DIMENSION + i*TILE_DIMENSION});
    }

    for (int i = 0; i < 2; i++){
        for (int j = 0; j < 3; j++){
            mGameState.collidables[4+ i*3 + j]->setPosition({mOrigin.x - 5.0f*TILE_DIMENSION+i*TILE_DIMENSION, mOrigin.y - 1.5f*TILE_DIMENSION + j*TILE_DIMENSION});
        }
    }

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

    /* ----------- DIALOGUE BOX ----------- */
    mGameState.dialogueBox = new Entity(
        { mGameState.npc->getPosition().x, mGameState.npc->getPosition().y},  // position
        { 1000, 600 },            // scale
        "assets/dialogueBox.png", // texture file address
        DIALOGUE_BOX            // entity type
    );

    mGameState.dialogueBox -> deactivate();

    /* ---------- WEB SHELF CLOSEUP ---------- */
    mGameState.webShelf = new Entity(
        { mOrigin.x, mOrigin.y},  // position
        { 1000, 600 },            // scale
        "assets/webShelfCloseup.png", // texture file address
        SHELF_CLOSEUP            // entity type
    );

    mGameState.webShelf->deactivate();

    /* ----------- SHELF X ----------- */
    mGameState.shelfX = new Entity(
        { mOrigin.x, mOrigin.y},  // position
        { 1000, 600 },            // scale
        "assets/shelfX.png", // texture file address
        SHELF_X            // entity type
    );

    mGameState.shelfX -> deactivate();

    /* ----------- SOAP ----------- */
    sizeRatio = 48.0f / 64.0f;

    mGameState.soap = new Entity(
        { mOrigin.x - 325.0f, mOrigin.y + 175.0f},  // position
        { 300.0f * sizeRatio, 300.0f },            // scale
        "assets/soap.png", // texture file address
        SOAP            // entity type
    );

    mGameState.soap -> deactivate();

    /* ----------- BIRD ----------- */
    std::map<Direction, std::vector<int>> birdAnimationAtlas = {
        {PERCH, {0, 1}},
        {LEFT, {8, 9, 10, 11, 12, 13, 14, 15}}
    };

    mGameState.bird = new Entity({
        {mOrigin.x - 5.0f*TILE_DIMENSION, mOrigin.y - 3.5f*TILE_DIMENSION},
        {35.0f, 35.0f},
        "assets/birdSprite.png",
        ATLAS,
        {3, 8},
        birdAnimationAtlas,
        BIRD,
        PERCH
    });

    mGameState.bird->setColliderDimensions({
        mGameState.bird->getScale().x/1.2f,
        mGameState.bird->getScale().y/2.0f
    });

    mGameState.bird->setAIType(IDLER);
    mGameState.bird->setAIState(IDLE);

    mGameState.bird->setSpeed(mGameState.player->getSpeed()/1.1f);

    mGameState.collidables.push_back(mGameState.bird); // last item so easy to remove
}

void LevelC::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);
    if (fabs(mGameState.player->getMovement().x) > 0.0f ||
        fabs(mGameState.player->getMovement().y) > 0.0f){
        if (!IsSoundPlaying(mGameState.walkSound)) PlaySound(mGameState.walkSound);
    }

    mGameState.bird->update(
        deltaTime,
        mGameState.player,
        mGameState.map,
        nullptr,
        0
    );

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

    if (mGameState.bird->getAIState() == FLYING && !mGameState.collidedBird){
        mGameState.collidedBird = true;
        mGameState.collidables.pop_back();
    }


    if (mGameState.player->getVelocity().x == 0 &&
        mGameState.player->getVelocity().y == 0){
        mGameState.player->setCurrentFrameIndex(0);
    }

    if (mGameState.player->isCollidingOpenDoor()){
        mGameState.nextSceneID = WIN_SCREEN;
    }

}

void LevelC::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.map->render();
    // mGameState.npc->render();
    mGameState.player->render();
    for (int i = 0; i < mGameState.collidables.size(); i++){ 
        mGameState.collidables[i]->render();
    }

    mGameState.bird->render();

    mGameState.dialogueBox->render();
    mGameState.webShelf->render();
    mGameState.shelfX->render();
    mGameState.soap->render();


    if (mGameState.dialogueBox->isActive()){
        Vector2 dialogueBoxPosition = mGameState.dialogueBox->getPosition();

        DrawText("This room needs some cleaning...", 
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

void LevelC::processInput(){
    mGameState.player->resetMovement();
    Vector2 mousePosition = GetMousePosition();

    if (!(mGameState.dialogueBox->isActive())
        && !(mGameState.closeupWebShelf)){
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
            if (mGameState.closeupWebShelf){
                // if currently in closeup view of shelf
                // if player clicks on soap
                if (mGameState.soap->isActive() &&
                    mousePosition.x >= mOrigin.x - 400.0f && mousePosition.x <= mOrigin.x - 100.0f &&
                    mousePosition.y >= mOrigin.y + 75.0f && mousePosition.y <= mOrigin.y + 275.0f){
                    PlaySound(mGameState.collectSound);
                    claimSoap();
                }

                // if the close button (for the shelf closeup) is pressed
                else if (mousePosition.x >= mOrigin.x - SCREEN_WIDTH/2.0f + 10 && mousePosition.x <= mOrigin.x - SCREEN_WIDTH/2.0f + 50 &&
                    mousePosition.y >= mOrigin.y - SCREEN_HEIGHT/2.0f + 10 && mousePosition.y <= mOrigin.y - SCREEN_HEIGHT/2.0f + 50){
                    setCloseupWebShelf(false);
                    mGameState.soap->deactivate();
                }
            }
            else{
                // currently outside closeup view
                // get absolute mouse position based on whole map
                mousePosition.x -= mOrigin.x - mGameState.player->getPosition().x;
                mousePosition.y -= mOrigin.y - mGameState.player->getPosition().y;

                // if shelf gets clicked
                Vector2 webShelfPos = { mOrigin.x - TILE_DIMENSION*1.0f, mOrigin.y-TILE_DIMENSION*3.5f};
                if (mousePosition.x >= webShelfPos.x - TILE_DIMENSION*3.0f/2.0f && mousePosition.x <= webShelfPos.x + TILE_DIMENSION*3.0f/2.0f &&
                mousePosition.y >= webShelfPos.y - TILE_DIMENSION/2.0f && mousePosition.y <= webShelfPos.y + TILE_DIMENSION/2.0f){
                    setCloseupWebShelf(true);
                    // show soap if not claimed
                    if (!mGameState.claimedSoap) mGameState.soap->activate();
                }

                // if web gets clicked (while soap is claimed)
                if (mGameState.claimedSoap){
                    for (int i = 0; i < NUM_WEBS; i++){
                        if (mousePosition.x >= mGameState.collidables[i]->getPosition().x - TILE_DIMENSION/2.0f && mousePosition.x <= mGameState.collidables[i]->getPosition().x  + TILE_DIMENSION/2.0f &&
                        mousePosition.y >= mGameState.collidables[i]->getPosition().y - TILE_DIMENSION/2.0f && mousePosition.y <= mGameState.collidables[i]->getPosition().y + TILE_DIMENSION/2.0f){
                            mGameState.collidables[i]->deactivate();
                        }
                    }
                }
            }
        }

    }

}

void LevelC::shutdown()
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
    delete mGameState.webShelf;
    mGameState.webShelf = nullptr;
    delete mGameState.soap;
    mGameState.soap = nullptr;
    delete mGameState.bird;
    mGameState.bird = nullptr;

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
    mGameState.claimedSoap = false;
    mGameState.closeupWebShelf = false;

    for (size_t i = 0; i < NUM_WEBS; i++){
        delete mGameState.collidables[i];
    }
    mGameState.collidables.clear();

    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
    UnloadSound(mGameState.collectSound);
    mGameState.collectSound = {};
    UnloadSound(mGameState.walkSound);
    mGameState.walkSound = {};
}
