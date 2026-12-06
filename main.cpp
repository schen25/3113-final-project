/**

* Author: Stacey Chen

* Assignment: Student's Choice

* Date due: Dec 7th, 2:00pm

* I pledge that I have completed this assignment without

* collaborating with anyone else, in conformance with the

* NYU School of Engineering Policies and Procedures on

* Academic Misconduct.

**/

#include "CS3113/ShaderProgram.h"

// Global Constants
// constexpr int SCREEN_WIDTH  = 1000,
//               SCREEN_HEIGHT = 600,
//               FPS           = 120;

// constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

// Global Variables
AppStatus gAppStatus   = RUNNING;
float gPreviousTicks   = 0.0f,
      gTimeAccumulator = 0.0f;

Scene                     *gCurrentScene = nullptr;
std::map<SceneID, Scene *> gLevels       = {};

Camera2D gCamera = { 0 };
ShaderProgram gShader;
Vector2 gLightPosition = { 0.0f, 0.0f };
Vector2 gMousePosition = GetMousePosition();

// Function Declarations
void switchToScene(Scene *scene);
void initialise();
void processInput();
void update();
void render();
void shutdown();

void switchToScene(Scene *scene)
{
    if (gCurrentScene) gCurrentScene->shutdown();
    gCurrentScene = scene;
    gCurrentScene->initialise();
    gCamera.target = gCurrentScene->getState().player->getPosition();
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Final Project");
    InitAudioDevice();

    gShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");

    gLevels[LEVEL_A] = new LevelA(ORIGIN, "#7e4544");
    gLevels[LEVEL_B] = new LevelB(ORIGIN, "#011627");

    switchToScene(gLevels[LEVEL_A]);

    gCamera.offset   = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

    SetTargetFPS(FPS);
}

void processInput()
{
    gCurrentScene->getState().player->resetMovement();

    if (!(gCurrentScene==gLevels[LEVEL_A]) || 
        (!(gCurrentScene->getState().dialogueBox->isActive()) &&
        !(gCurrentScene->getState().closeupShelfAtoG || 
            gCurrentScene->getState().closeupShelfHtoM ||
            gCurrentScene->getState().closeupShelfNtoS ||
            gCurrentScene->getState().closeupShelfTtoZ) )
        ){
        if      (IsKeyDown(KEY_A)) gCurrentScene->getState().player->moveLeft();
        else if (IsKeyDown(KEY_D)) gCurrentScene->getState().player->moveRight();
        else if (IsKeyDown(KEY_W)) gCurrentScene->getState().player->moveUp();
        else if (IsKeyDown(KEY_S)) gCurrentScene->getState().player->moveDown();
    }



    if (GetLength(gCurrentScene->getState().player->getMovement()) > 1.0f) 
        gCurrentScene->getState().player->normaliseMovement();
    
    if (IsKeyPressed(KEY_E) && gCurrentScene==gLevels[LEVEL_A]){
        if (gCurrentScene->getState().npc->getAIState() == WAITING && 
            !gCurrentScene->getState().dialogueBox->isActive()){
            gCurrentScene->getState().dialogueBox->activate();
        }
    }
    
    if (IsKeyPressed(KEY_ENTER) && gCurrentScene==gLevels[LEVEL_A]){
        if (gCurrentScene->getState().dialogueBox->isActive()){
            gCurrentScene->getState().dialogueBox->deactivate();
        }
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        if (gCurrentScene==gLevels[LEVEL_A] && 
            !gCurrentScene->getState().dialogueBox->isActive()){
            if (gCurrentScene->getState().closeupShelfAtoG || 
                gCurrentScene->getState().closeupShelfHtoM ||
                gCurrentScene->getState().closeupShelfNtoS ||
                gCurrentScene->getState().closeupShelfTtoZ ){
                // if currently in closeup view of a shelf

                if (gCurrentScene->getState().closeupOpenBook){
                    // if the close button (for open book) is pressed
                    if (gMousePosition.x >= ORIGIN.x - SCREEN_WIDTH/2.0f + 130 && gMousePosition.x <= ORIGIN.x - SCREEN_WIDTH/2.0f + 170 &&
                        gMousePosition.y >= ORIGIN.y - SCREEN_HEIGHT/2.0f + 50 && gMousePosition.y <= ORIGIN.y - SCREEN_HEIGHT/2.0f + 90){
                        gCurrentScene->setCloseupOpenBook(false);

                        gCurrentScene->getState().redKey->deactivate();
                        gCurrentScene->getState().yellowKey->deactivate();
                        gCurrentScene->getState().greenKey->deactivate();
                        gCurrentScene->getState().blueKey->deactivate();
                    }
                    // if player clicks on red key
                    else if (gCurrentScene->getState().redKey->isActive() && 
                            gMousePosition.x >= ORIGIN.x + 100.0f && gMousePosition.x <= ORIGIN.x + 200.0f &&
                            gMousePosition.y >= ORIGIN.y - 100.0f && gMousePosition.y <= ORIGIN.y + 100.0f){
                        PlaySound(gCurrentScene->getState().collectSound);
                        gCurrentScene-> claimRedKey();
                    }
                    // if player clicks on yellow key
                    else if (gCurrentScene->getState().yellowKey->isActive() && 
                            gMousePosition.x >= ORIGIN.x + 100.0f && gMousePosition.x <= ORIGIN.x + 200.0f &&
                            gMousePosition.y >= ORIGIN.y - 100.0f && gMousePosition.y <= ORIGIN.y + 100.0f){
                        PlaySound(gCurrentScene->getState().collectSound);
                        gCurrentScene-> claimYellowKey();
                    }
                    // if player clicks on green key
                    else if (gCurrentScene->getState().greenKey->isActive() && 
                            gMousePosition.x >= ORIGIN.x + 100.0f && gMousePosition.x <= ORIGIN.x + 200.0f &&
                            gMousePosition.y >= ORIGIN.y - 100.0f && gMousePosition.y <= ORIGIN.y + 100.0f){
                        PlaySound(gCurrentScene->getState().collectSound);
                        gCurrentScene-> claimGreenKey();
                    }
                    // if player clicks on blue key
                    else if (gCurrentScene->getState().blueKey->isActive() && 
                            gMousePosition.x >= ORIGIN.x + 100.0f && gMousePosition.x <= ORIGIN.x + 200.0f &&
                            gMousePosition.y >= ORIGIN.y - 100.0f && gMousePosition.y <= ORIGIN.y + 100.0f){
                        PlaySound(gCurrentScene->getState().collectSound);
                        gCurrentScene-> claimBlueKey();
                    }
                }
                // if the close button (for the shelf closeup) is pressed
                else if (gMousePosition.x >= ORIGIN.x - SCREEN_WIDTH/2.0f + 10 && gMousePosition.x <= ORIGIN.x - SCREEN_WIDTH/2.0f + 50 &&
                    gMousePosition.y >= ORIGIN.y - SCREEN_HEIGHT/2.0f + 10 && gMousePosition.y <= ORIGIN.y - SCREEN_HEIGHT/2.0f + 50){
                    gCurrentScene->setCloseupShelfAtoG(false);
                    gCurrentScene->setCloseupShelfHtoM(false);
                    gCurrentScene->setCloseupShelfNtoS(false);
                    gCurrentScene->setCloseupShelfTtoZ(false);
                }
                // if book is pressed
                else if (gMousePosition.x >= ORIGIN.x - SCREEN_WIDTH/2.0f + 10 && gMousePosition.x <= ORIGIN.x + SCREEN_WIDTH/2.0f + 10 &&
                gMousePosition.y >= ORIGIN.y - SCREEN_HEIGHT/2.0f + 10 && gMousePosition.y <= ORIGIN.y + SCREEN_HEIGHT/2.0f - 10){
                    gCurrentScene->setCloseupOpenBook(true);
                    PlaySound(gCurrentScene->getState().pageSound);

                    // if green O book is pressed
                    if (gCurrentScene->getState().closeupShelfNtoS &&
                            gMousePosition.x >= ORIGIN.x - 100.0f && gMousePosition.x <= ORIGIN.x &&
                            gMousePosition.y >= ORIGIN.y - SCREEN_HEIGHT/2.0f + 10 && gMousePosition.y <= ORIGIN.y + SCREEN_HEIGHT/2.0f - 10){ 
                            // show the key if it hasn't been discovered yet
                            if (!gCurrentScene->getState().claimedGreenKey)gCurrentScene->getState().greenKey->activate();
                    }
                    // if blue U book is pressed
                    else if (gCurrentScene->getState().closeupShelfTtoZ &&
                            gMousePosition.x >= ORIGIN.x - 300.0f && gMousePosition.x <= ORIGIN.x - 200.0f &&
                            gMousePosition.y >= ORIGIN.y - SCREEN_HEIGHT/2.0f + 10 && gMousePosition.y <= ORIGIN.y + SCREEN_HEIGHT/2.0f - 10){ 
                            // show the key if it hasn't been discovered yet
                            if (!gCurrentScene->getState().claimedBlueKey)gCurrentScene->getState().blueKey->activate();
                    }
                    // if red V book is pressed
                    else if (gCurrentScene->getState().closeupShelfTtoZ &&
                            gMousePosition.x >= ORIGIN.x - 200.0f && gMousePosition.x <= ORIGIN.x - 100.0f &&
                            gMousePosition.y >= ORIGIN.y - SCREEN_HEIGHT/2.0f + 10 && gMousePosition.y <= ORIGIN.y + SCREEN_HEIGHT/2.0f - 10){ 

                            // show the key if it hasn't been discovered yet
                            if (!gCurrentScene->getState().claimedRedKey)gCurrentScene->getState().redKey->activate();
                    }
                    // if yellow/orange X book is pressed
                    else if (gCurrentScene->getState().closeupShelfTtoZ &&
                            gMousePosition.x >= ORIGIN.x + 300.0f && gMousePosition.x <= ORIGIN.x + 400.0f &&
                            gMousePosition.y >= ORIGIN.y - SCREEN_HEIGHT/2.0f + 10 && gMousePosition.y <= ORIGIN.y + SCREEN_HEIGHT/2.0f - 10){ 
                            // show the key if it hasn't been discovered yet
                            if (!gCurrentScene->getState().claimedYellowKey)gCurrentScene->getState().yellowKey->activate();
                    }
                }  
            }
            else { // currently outside closeup view
                // get absolute mouse position based on whole map
                gMousePosition.x -= ORIGIN.x - gCurrentScene->getState().player->getPosition().x;
                gMousePosition.y -= ORIGIN.y - gCurrentScene->getState().player->getPosition().y;
                
                Vector2 shelfAtoGPos = { ORIGIN.x -75.0f*2.0f, ORIGIN.y-75.0f*1.5f};
                Vector2 shelfHtoMPos = { ORIGIN.x +75.0f*3.0f, ORIGIN.y-75.0f*1.5f};
                Vector2 shelfNtoSPos = { ORIGIN.x -75.0f*2.0f, ORIGIN.y+75.0f*1.5f};
                Vector2 shelfTtoZPos = { ORIGIN.x +75.0f*3.0f, ORIGIN.y+75.0f*1.5f};

                // shelf A to G
                if (gMousePosition.x >= shelfAtoGPos.x - 75.0f*3.0f/2.0f && gMousePosition.x <= shelfAtoGPos.x + 75.0f*3.0f/2.0f &&
                    gMousePosition.y >= shelfAtoGPos.y - 75.0f/2.0f && gMousePosition.y <= shelfAtoGPos.y + 75.0f/2.0f){
                    gCurrentScene->setCloseupShelfAtoG(true);
                }
                // shelf H to M
                else if (gMousePosition.x >= shelfHtoMPos.x - 75.0f*3.0f/2.0f && gMousePosition.x <= shelfHtoMPos.x + 75.0f*3.0f/2.0f &&
                    gMousePosition.y >= shelfHtoMPos.y - 75.0f/2.0f && gMousePosition.y <= shelfHtoMPos.y + 75.0f/2.0f){
                    gCurrentScene->setCloseupShelfHtoM(true);
                }
                // shelf N to S
                else if (gMousePosition.x >= shelfNtoSPos.x - 75.0f*3.0f/2.0f && gMousePosition.x <= shelfNtoSPos.x + 75.0f*3.0f/2.0f &&
                    gMousePosition.y >= shelfNtoSPos.y - 75.0f/2.0f && gMousePosition.y <= shelfNtoSPos.y + 75.0f/2.0f){
                    gCurrentScene->setCloseupShelfNtoS(true);
                }
                // shelf T to Z
                else if (gMousePosition.x >= shelfTtoZPos.x - 75.0f*3.0f/2.0f && gMousePosition.x <= shelfTtoZPos.x + 75.0f*3.0f/2.0f &&
                    gMousePosition.y >= shelfTtoZPos.y - 75.0f/2.0f && gMousePosition.y <= shelfTtoZPos.y + 75.0f/2.0f){
                    gCurrentScene->setCloseupShelfTtoZ(true);
                }
                else {
                    Vector2 paintingPos = gCurrentScene->getState().painting->getPosition();

                    // clicking on the painting
                    if (gMousePosition.x >= paintingPos.x - 112.5f/2.0f && gMousePosition.x <= paintingPos.x + 112.5f/2.0f &&
                        gMousePosition.y >= paintingPos.y - 150.0f/2.0f && gMousePosition.y <= paintingPos.y + 150.0f/2.0f){
                        Direction paintingDir = gCurrentScene->getState().painting->getDirection();
                        Direction newPaintingDir = static_cast<Direction>(PAINT1 + ((paintingDir - PAINT1 + 1) % 4));
                        gCurrentScene->getState().painting->setDirection(newPaintingDir);
                    }
                }
            }
            
        }
    }

    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
}

void update()
{
    float ticks = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);

        Vector2 cameraTarget = { gCurrentScene->getState().player->getPosition().x,
                                 gCurrentScene->getState().player->getPosition().y };
        
        if (gCurrentScene==gLevels[LEVEL_A]){
            if (gCurrentScene->getState().closeupShelfAtoG ||
            gCurrentScene->getState().closeupShelfHtoM ||
            gCurrentScene->getState().closeupShelfNtoS ||
            gCurrentScene->getState().closeupShelfTtoZ){
                cameraTarget = ORIGIN;
            }
            else if (gCurrentScene->getState().dialogueBox->isActive()){
                cameraTarget = gCurrentScene->getState().npc->getPosition();
            }
        }

        panCamera(&gCamera, &cameraTarget);

        gLightPosition = gCurrentScene->getState().player->getPosition();

        deltaTime -= FIXED_TIMESTEP;
    }

    gMousePosition = GetMousePosition();
}

void render()
{
    BeginDrawing();
    BeginMode2D(gCamera);
    // gShader.begin();

    // gShader.setVector2("lightPosition", gLightPosition);
    gCurrentScene->render();

    // gShader.end();
    EndMode2D();
    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;
    gLevels.clear();

    gShader.unload();

    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();

        if (gCurrentScene->getState().nextSceneID != NO_SCENE)
        {
            SceneID id = gCurrentScene->getState().nextSceneID;
            switchToScene(gLevels[id]);
        }

        render();
    }

    shutdown();

    return 0;
}