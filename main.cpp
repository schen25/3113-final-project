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
    if (gCurrentScene->getState().player) gCamera.target = gCurrentScene->getState().player->getPosition();
    else gCamera.target = {ORIGIN.x, ORIGIN.y};
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Final Project");
    InitAudioDevice();

    gShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");

    gLevels[MENU] = new Menu(ORIGIN, "#7e4544");
    gLevels[LEVEL_A] = new LevelA(ORIGIN, "#2c262b");
    gLevels[LEVEL_B] = new LevelB(ORIGIN, "#2c262b");
    gLevels[LEVEL_C] = new LevelC(ORIGIN, "#2c262b");
    gLevels[WIN_SCREEN] = new Win(ORIGIN, "#b7c17f");

    switchToScene(gLevels[MENU]);

    gCamera.offset   = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

    SetTargetFPS(FPS);
}

void processInput()
{
    gCurrentScene->processInput();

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

        Vector2 cameraTarget;
        
        if (gCurrentScene->getState().player) 
            cameraTarget= { gCurrentScene->getState().player->getPosition().x,
                            gCurrentScene->getState().player->getPosition().y };
        else cameraTarget = {ORIGIN.x, ORIGIN.y};
        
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
        if (gCurrentScene==gLevels[LEVEL_B]){
            if (gCurrentScene->getState().dialogueBox->isActive()){
                cameraTarget = gCurrentScene->getState().npc->getPosition();
            }
        }
        if (gCurrentScene==gLevels[LEVEL_C]){
            if (gCurrentScene->getState().dialogueBox->isActive()){
                cameraTarget = gCurrentScene->getState().npc->getPosition();
            }
            if (gCurrentScene->getState().closeupWebShelf){
                cameraTarget = ORIGIN;
            }
        }

        panCamera(&gCamera, &cameraTarget);

        if (gCurrentScene->getState().player) gLightPosition = gCurrentScene->getState().player->getPosition();

        deltaTime -= FIXED_TIMESTEP;
    }

    gMousePosition = GetMousePosition();
}

void render()
{
    BeginDrawing();
    BeginMode2D(gCamera);
    if (gCurrentScene==gLevels[LEVEL_C]){
            gShader.begin();

            gShader.setVector2("lightPosition", gLightPosition);
            gCurrentScene->render();

            gShader.end();
    }

    else{
        gCurrentScene->render();
    }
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