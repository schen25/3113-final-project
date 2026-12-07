#include "LevelA.h"

LevelA::LevelA()                                      : Scene{ {},     nullptr   } {}
LevelA::LevelA(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

LevelA::~LevelA() { shutdown(); }

void LevelA::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgm = LoadMusicStream("assets/MapleLeafRag.mp3");
    SetMusicVolume(mGameState.bgm, 0.33f);
    PlayMusicStream(mGameState.bgm);

    mGameState.collectSound = LoadSound("assets/collect.wav"); // from https://opengameart.org/content/plingy-coin
    mGameState.pageSound = LoadSound("assets/pageSound.wav"); // from https://opengameart.org/content/page-turning-sfx-sound-effect
    mGameState.walkSound = LoadSound("assets/walkingSound.mp3"); // from https://pixabay.com/sound-effects/film-special-effects-footstep-1-83098/

    /* ----------- MAP ----------- */
    mGameState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,   // map grid cols & rows
        (unsigned int *) mLevelData, // grid data
        "assets/map.png",   // texture filepath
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
        "assets/playerSprite.png",                   // from https://opengameart.org/content/rpg-character-sprites
        ATLAS,                                       // single image or atlas?
        { 3, 4 },                                    // atlas dimensions
        playerAnimationAtlas,                        // actual atlas
        PLAYER                                       // entity type
    );

    mGameState.player->setColliderDimensions({
        mGameState.player->getScale().x / 1.5f,
        mGameState.player->getScale().y
    });

    /* ----------- NPC ----------- */
    std::map<Direction, std::vector<int>> npcAnimationAtlas = {
        { DOWN,  {  0   }},
        { LEFT,  {  3   }},
        { UP,    {  2   }},
        { RIGHT, {  1   }}
    };

    mGameState.npc = new Entity(
        { mOrigin.x + (LEVEL_WIDTH / 2.0f - 5.0f)*TILE_DIMENSION, mOrigin.y - (LEVEL_HEIGHT / 2.0f - 3.5f)*TILE_DIMENSION},  // position
        { 70.0f * sizeRatio, 70.0f },             // scale
        "assets/npcSprite.png",                   // from https://opengameart.org/content/rpg-character-sprites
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

    /* ----------- PAINTING ----------- */
    std::map<Direction, std::vector<int>> paintingAnimationAtlas = {
        { PAINT1,  { 0 }},
        { PAINT2,  { 1 }},
        { PAINT3,  { 2 }},
        { PAINT4,  { 3 }}
    };

    sizeRatio = 48.0f / 64.0f;

    mGameState.painting = new Entity(
        { mOrigin.x - (LEVEL_WIDTH / 2.0f - 2.5f)*TILE_DIMENSION, mOrigin.y + (LEVEL_HEIGHT / 2.0f - 4.5f)*TILE_DIMENSION},  // position
        { 150.0f * sizeRatio, 150.0f },                // scale
        "assets/painting.png",                   // texture file address
        ATLAS,                                       // single image or atlas?
        { 1, 4 },                                    // atlas dimensions
        paintingAnimationAtlas,                        // actual atlas
        PAINTING,                                       // entity type
        PAINT1                                        // initial direction
    );

    /* ----------- SHELF A-G CLOSEUP ----------- */
    mGameState.shelfAtoG = new Entity(
        { mOrigin.x, mOrigin.y},  // position
        { 1000, 600 },            // scale
        "assets/shelfCloseupAtoG.png", // texture file address
        SHELF_CLOSEUP            // entity type
    );

    mGameState.shelfAtoG -> deactivate();

    /* ----------- SHELF H-M CLOSEUP ----------- */
    mGameState.shelfHtoM = new Entity(
        { mOrigin.x, mOrigin.y},  // position
        { 1000, 600 },            // scale
        "assets/shelfCloseupHtoM.png", // texture file address
        SHELF_CLOSEUP            // entity type
    );

    mGameState.shelfHtoM -> deactivate();

    /* ----------- SHELF N-S CLOSEUP ----------- */
    mGameState.shelfNtoS = new Entity(
        { mOrigin.x, mOrigin.y},  // position
        { 1000, 600 },            // scale
        "assets/shelfCloseupNtoS.png", // texture file address
        SHELF_CLOSEUP            // entity type
    );

    mGameState.shelfNtoS -> deactivate();

    /* ----------- SHELF T-Z CLOSEUP ----------- */
    mGameState.shelfTtoZ = new Entity(
        { mOrigin.x, mOrigin.y},  // position
        { 1000, 600 },            // scale
        "assets/shelfCloseupTtoZ.png", // texture file address
        SHELF_CLOSEUP            // entity type
    );

    mGameState.shelfTtoZ -> deactivate();

    /* ----------- SHELF X ----------- */
    mGameState.shelfX = new Entity(
        { mOrigin.x, mOrigin.y},  // position
        { 1000, 600 },            // scale
        "assets/shelfX.png", // texture file address
        SHELF_X            // entity type
    );

    mGameState.shelfX -> deactivate();

    /* ----------- OPEN BOOK CLOSEUP ----------- */
    mGameState.openBook = new Entity(
        { mOrigin.x, mOrigin.y},  // position
        { 1000, 600 },            // scale
        "assets/bookPopup.png",  // texture file address
        OPEN_BOOK_CLOSEUP        // entity type
    );

    mGameState.openBook -> deactivate();

    /* ----------- OPEN BOOK X ----------- */
    mGameState.openBookX = new Entity(
        { mOrigin.x, mOrigin.y},  // position
        { 1000, 600 },            // scale
        "assets/bookX.png",  // texture file address
        OPEN_BOOK_X        // entity type
    );

    mGameState.openBookX -> deactivate();

    /* ----------- RED KEY ----------- */
    mGameState.redKey = new Entity(
        { mOrigin.x + 125, mOrigin.y},  // position
        { 300.0f * sizeRatio, 300.0f },            // scale
        "assets/redKey.png", // texture file address
        KEY            // entity type
    );

    mGameState.redKey -> deactivate();

    /* ----------- YELLOW KEY ----------- */
    mGameState.yellowKey = new Entity(
        { mOrigin.x + 125, mOrigin.y},  // position
        { 300.0f * sizeRatio, 300.0f },            // scale
        "assets/yellowKey.png", // texture file address
        KEY            // entity type
    );

    mGameState.yellowKey -> deactivate();

    /* ----------- GREEN KEY ----------- */
    mGameState.greenKey = new Entity(
        { mOrigin.x + 125, mOrigin.y},  // position
        { 300.0f * sizeRatio, 300.0f },            // scale
        "assets/greenKey.png", // texture file address
        KEY            // entity type
    );

    mGameState.greenKey -> deactivate();

    /* ----------- BLUE KEY ----------- */
    mGameState.blueKey = new Entity(
        { mOrigin.x + 125, mOrigin.y},  // position
        { 300.0f * sizeRatio, 300.0f },            // scale
        "assets/blueKey.png", // texture file address
        KEY            // entity type
    );

    mGameState.blueKey -> deactivate();

    /* ----------- DIALOGUE BOX ----------- */
    mGameState.dialogueBox = new Entity(
        { mGameState.npc->getPosition().x, mGameState.npc->getPosition().y},  // position
        { 1000, 600 },            // scale
        "assets/dialogueBox.png", // texture file address
        DIALOGUE_BOX            // entity type
    );

    mGameState.dialogueBox -> deactivate();

}

void LevelA::update(float deltaTime)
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
        mGameState.npc, // collidable entities
        1               // col. entity count
    );

    mGameState.npc->update(
        deltaTime,
        mGameState.player,
        mGameState.map,
        nullptr,
        0
    );

    if (mGameState.player->getVelocity().x == 0 &&
        mGameState.player->getVelocity().y == 0){
        mGameState.player->setCurrentFrameIndex(0);
    }

    if (mGameState.claimedRedKey 
        && mGameState.claimedYellowKey 
        && mGameState.claimedGreenKey 
        && mGameState.claimedBlueKey){
            mLevelData[2*LEVEL_WIDTH + 15] = 19;
            if (mGameState.player->isCollidingOpenDoor()){
                mGameState.nextSceneID = LEVEL_B;
            }
    }
    // if (mGameState.player->getPosition().y > END_GAME_THRESHOLD) mGameState.nextSceneID = LEVEL_B;
}

void LevelA::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.map->render();
    mGameState.npc->render();
    mGameState.player->render();
    mGameState.painting->render();
    mGameState.shelfAtoG->render();
    mGameState.shelfHtoM->render();
    mGameState.shelfNtoS->render();
    mGameState.shelfTtoZ->render();
    mGameState.shelfX->render();
    mGameState.openBook->render();
    mGameState.openBookX->render();
    mGameState.redKey->render();
    mGameState.yellowKey->render();
    mGameState.greenKey->render();
    mGameState.blueKey->render();
    mGameState.dialogueBox->render();

    if (mGameState.dialogueBox->isActive()){
        Vector2 dialogueBoxPosition = mGameState.dialogueBox->getPosition();
        if (mGameState.claimedRedKey 
            && mGameState.claimedYellowKey 
            && mGameState.claimedGreenKey 
            && mGameState.claimedBlueKey){
            DrawText("You found my keys? Thank you so much!!! The door's open now!", 
                dialogueBoxPosition.x - SCREEN_WIDTH/2.0f+ 70.0f,
                dialogueBoxPosition.y+SCREEN_HEIGHT/2.0f-150.0f,
                20,
                ColorFromHex("#100e0e")
            );
        }
        else{
            DrawText("I would open the door, but I lost my keys again. :( Must have been when I was\ndozing o-- err I mean, doing my reading assignment.", 
                dialogueBoxPosition.x - SCREEN_WIDTH/2.0f+ 70.0f,
                dialogueBoxPosition.y+SCREEN_HEIGHT/2.0f-150.0f,
                20,
                ColorFromHex("#100e0e")
            );
        }
        DrawText("Press ENTER to close this message.",
            dialogueBoxPosition.x-SCREEN_WIDTH/2.0f+ 70.0f,
            dialogueBoxPosition.y+SCREEN_HEIGHT/2.0f-80.0f,
            20,
            ColorFromHex("#7f6060")
        );
    }
}

void LevelA::processInput(){
    mGameState.player->resetMovement();
    Vector2 mousePosition = GetMousePosition();

    if (!(mGameState.dialogueBox->isActive()) &&
        !(mGameState.closeupShelfAtoG || 
            mGameState.closeupShelfHtoM ||
            mGameState.closeupShelfNtoS ||
            mGameState.closeupShelfTtoZ) 
        ){
        if      (IsKeyDown(KEY_A)) mGameState.player->moveLeft();
        else if (IsKeyDown(KEY_D)) mGameState.player->moveRight();
        else if (IsKeyDown(KEY_W)) mGameState.player->moveUp();
        else if (IsKeyDown(KEY_S)) mGameState.player->moveDown();
    }

    if (GetLength(mGameState.player->getMovement()) > 1.0f) 
        mGameState.player->normaliseMovement();
    
    if (IsKeyPressed(KEY_E)){
        if (mGameState.npc->getAIState() == WAITING && 
            !mGameState.dialogueBox->isActive()){
            mGameState.dialogueBox->activate();
        }
    }
    
    if (IsKeyPressed(KEY_ENTER)){
        if (mGameState.dialogueBox->isActive()){
            mGameState.dialogueBox->deactivate();
        }
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        if (!mGameState.dialogueBox->isActive()){
            if (mGameState.closeupShelfAtoG || 
                mGameState.closeupShelfHtoM ||
                mGameState.closeupShelfNtoS ||
                mGameState.closeupShelfTtoZ ){
                // if currently in closeup view of a shelf

                if (mGameState.closeupOpenBook){
                    // if the close button (for open book) is pressed
                    if (mousePosition.x >= mOrigin.x - SCREEN_WIDTH/2.0f + 130 && mousePosition.x <= mOrigin.x - SCREEN_WIDTH/2.0f + 170 &&
                        mousePosition.y >= mOrigin.y - SCREEN_HEIGHT/2.0f + 50 && mousePosition.y <= mOrigin.y - SCREEN_HEIGHT/2.0f + 90){
                        setCloseupOpenBook(false);

                        mGameState.redKey->deactivate();
                        mGameState.yellowKey->deactivate();
                        mGameState.greenKey->deactivate();
                        mGameState.blueKey->deactivate();
                    }
                    // if player clicks on red key
                    else if (mGameState.redKey->isActive() && 
                            mousePosition.x >= mOrigin.x + 100.0f && mousePosition.x <= mOrigin.x + 200.0f &&
                            mousePosition.y >= mOrigin.y - 100.0f && mousePosition.y <= mOrigin.y + 100.0f){
                        PlaySound(mGameState.collectSound);
                         claimRedKey();
                    }
                    // if player clicks on yellow key
                    else if (mGameState.yellowKey->isActive() && 
                            mousePosition.x >= mOrigin.x + 100.0f && mousePosition.x <= mOrigin.x + 200.0f &&
                            mousePosition.y >= mOrigin.y - 100.0f && mousePosition.y <= mOrigin.y + 100.0f){
                        PlaySound(mGameState.collectSound);
                         claimYellowKey();
                    }
                    // if player clicks on green key
                    else if (mGameState.greenKey->isActive() && 
                            mousePosition.x >= mOrigin.x + 100.0f && mousePosition.x <= mOrigin.x + 200.0f &&
                            mousePosition.y >= mOrigin.y - 100.0f && mousePosition.y <= mOrigin.y + 100.0f){
                        PlaySound(mGameState.collectSound);
                         claimGreenKey();
                    }
                    // if player clicks on blue key
                    else if (mGameState.blueKey->isActive() && 
                            mousePosition.x >= mOrigin.x + 100.0f && mousePosition.x <= mOrigin.x + 200.0f &&
                            mousePosition.y >= mOrigin.y - 100.0f && mousePosition.y <= mOrigin.y + 100.0f){
                        PlaySound(mGameState.collectSound);
                         claimBlueKey();
                    }
                }
                // if the close button (for the shelf closeup) is pressed
                else if (mousePosition.x >= mOrigin.x - SCREEN_WIDTH/2.0f + 10 && mousePosition.x <= mOrigin.x - SCREEN_WIDTH/2.0f + 50 &&
                    mousePosition.y >= mOrigin.y - SCREEN_HEIGHT/2.0f + 10 && mousePosition.y <= mOrigin.y - SCREEN_HEIGHT/2.0f + 50){
                    setCloseupShelfAtoG(false);
                    setCloseupShelfHtoM(false);
                    setCloseupShelfNtoS(false);
                    setCloseupShelfTtoZ(false);
                }
                // if book is pressed
                else if (mousePosition.x >= mOrigin.x - SCREEN_WIDTH/2.0f + 10 && mousePosition.x <= mOrigin.x + SCREEN_WIDTH/2.0f + 10 &&
                mousePosition.y >= mOrigin.y - SCREEN_HEIGHT/2.0f + 10 && mousePosition.y <= mOrigin.y + SCREEN_HEIGHT/2.0f - 10){
                    setCloseupOpenBook(true);
                    PlaySound(mGameState.pageSound);

                    // if green O book is pressed
                    if (mGameState.closeupShelfNtoS &&
                            mousePosition.x >= mOrigin.x - 100.0f && mousePosition.x <= mOrigin.x &&
                            mousePosition.y >= mOrigin.y - SCREEN_HEIGHT/2.0f + 10 && mousePosition.y <= mOrigin.y + SCREEN_HEIGHT/2.0f - 10){ 
                            // show the key if it hasn't been discovered yet
                            if (!mGameState.claimedGreenKey)mGameState.greenKey->activate();
                    }
                    // if blue U book is pressed
                    else if (mGameState.closeupShelfTtoZ &&
                            mousePosition.x >= mOrigin.x - 300.0f && mousePosition.x <= mOrigin.x - 200.0f &&
                            mousePosition.y >= mOrigin.y - SCREEN_HEIGHT/2.0f + 10 && mousePosition.y <= mOrigin.y + SCREEN_HEIGHT/2.0f - 10){ 
                            // show the key if it hasn't been discovered yet
                            if (!mGameState.claimedBlueKey)mGameState.blueKey->activate();
                    }
                    // if red V book is pressed
                    else if (mGameState.closeupShelfTtoZ &&
                            mousePosition.x >= mOrigin.x - 200.0f && mousePosition.x <= mOrigin.x - 100.0f &&
                            mousePosition.y >= mOrigin.y - SCREEN_HEIGHT/2.0f + 10 && mousePosition.y <= mOrigin.y + SCREEN_HEIGHT/2.0f - 10){ 

                            // show the key if it hasn't been discovered yet
                            if (!mGameState.claimedRedKey)mGameState.redKey->activate();
                    }
                    // if yellow/orange X book is pressed
                    else if (mGameState.closeupShelfTtoZ &&
                            mousePosition.x >= mOrigin.x + 300.0f && mousePosition.x <= mOrigin.x + 400.0f &&
                            mousePosition.y >= mOrigin.y - SCREEN_HEIGHT/2.0f + 10 && mousePosition.y <= mOrigin.y + SCREEN_HEIGHT/2.0f - 10){ 
                            // show the key if it hasn't been discovered yet
                            if (!mGameState.claimedYellowKey)mGameState.yellowKey->activate();
                    }
                }  
            }
            else { // currently outside closeup view
                // get absolute mouse position based on whole map
                mousePosition.x -= mOrigin.x - mGameState.player->getPosition().x;
                mousePosition.y -= mOrigin.y - mGameState.player->getPosition().y;
                
                Vector2 shelfAtoGPos = { mOrigin.x -75.0f*2.0f, mOrigin.y-75.0f*1.5f};
                Vector2 shelfHtoMPos = { mOrigin.x +75.0f*3.0f, mOrigin.y-75.0f*1.5f};
                Vector2 shelfNtoSPos = { mOrigin.x -75.0f*2.0f, mOrigin.y+75.0f*1.5f};
                Vector2 shelfTtoZPos = { mOrigin.x +75.0f*3.0f, mOrigin.y+75.0f*1.5f};

                // shelf A to G
                if (mousePosition.x >= shelfAtoGPos.x - 75.0f*3.0f/2.0f && mousePosition.x <= shelfAtoGPos.x + 75.0f*3.0f/2.0f &&
                    mousePosition.y >= shelfAtoGPos.y - 75.0f/2.0f && mousePosition.y <= shelfAtoGPos.y + 75.0f/2.0f){
                    setCloseupShelfAtoG(true);
                }
                // shelf H to M
                else if (mousePosition.x >= shelfHtoMPos.x - 75.0f*3.0f/2.0f && mousePosition.x <= shelfHtoMPos.x + 75.0f*3.0f/2.0f &&
                    mousePosition.y >= shelfHtoMPos.y - 75.0f/2.0f && mousePosition.y <= shelfHtoMPos.y + 75.0f/2.0f){
                    setCloseupShelfHtoM(true);
                }
                // shelf N to S
                else if (mousePosition.x >= shelfNtoSPos.x - 75.0f*3.0f/2.0f && mousePosition.x <= shelfNtoSPos.x + 75.0f*3.0f/2.0f &&
                    mousePosition.y >= shelfNtoSPos.y - 75.0f/2.0f && mousePosition.y <= shelfNtoSPos.y + 75.0f/2.0f){
                    setCloseupShelfNtoS(true);
                }
                // shelf T to Z
                else if (mousePosition.x >= shelfTtoZPos.x - 75.0f*3.0f/2.0f && mousePosition.x <= shelfTtoZPos.x + 75.0f*3.0f/2.0f &&
                    mousePosition.y >= shelfTtoZPos.y - 75.0f/2.0f && mousePosition.y <= shelfTtoZPos.y + 75.0f/2.0f){
                    setCloseupShelfTtoZ(true);
                }
                else {
                    Vector2 paintingPos = mGameState.painting->getPosition();

                    // clicking on the painting
                    if (mousePosition.x >= paintingPos.x - 112.5f/2.0f && mousePosition.x <= paintingPos.x + 112.5f/2.0f &&
                        mousePosition.y >= paintingPos.y - 150.0f/2.0f && mousePosition.y <= paintingPos.y + 150.0f/2.0f){
                        Direction paintingDir = mGameState.painting->getDirection();
                        Direction newPaintingDir = static_cast<Direction>(PAINT1 + ((paintingDir - PAINT1 + 1) % 4));
                        mGameState.painting->setDirection(newPaintingDir);
                    }
                }
            }
            
        }
    }
}

void LevelA::shutdown()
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

    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
    UnloadSound(mGameState.collectSound);
    mGameState.collectSound = {};
    UnloadSound(mGameState.pageSound);
    mGameState.pageSound = {};
    UnloadSound(mGameState.walkSound);
    mGameState.walkSound = {};
}
