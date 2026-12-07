#ifndef SCENE_H
#define SCENE_H

#include "Entity.h"

struct GameState
{
    Entity *player = nullptr;
    Entity *npc = nullptr;
    Map    *map = nullptr;
    Entity *painting = nullptr;
    Entity *dialogueBox = nullptr;

    Entity *shelfAtoG = nullptr;
    Entity *shelfHtoM = nullptr;
    Entity *shelfNtoS = nullptr;
    Entity *shelfTtoZ = nullptr;

    Entity *shelfX = nullptr;

    Entity *openBook = nullptr;
    Entity *openBookX = nullptr;

    Entity *redKey = nullptr;
    Entity *yellowKey = nullptr;
    Entity *greenKey = nullptr;
    Entity *blueKey = nullptr;

    std::vector<Entity*> collidables;
    Entity *crate = nullptr;
    Entity *fishCrate = nullptr;
    Entity *cat = nullptr;

    Entity *webShelf = nullptr;
    Entity *soap = nullptr;
    Entity *bird = nullptr;

    bool closeupShelfAtoG = false;
    bool closeupShelfHtoM = false;
    bool closeupShelfNtoS = false;
    bool closeupShelfTtoZ = false;
    bool closeupOpenBook = false;
    bool claimedRedKey = false;
    bool claimedYellowKey = false;
    bool claimedGreenKey = false;
    bool claimedBlueKey = false;
    bool claimedFish = false;
    bool appearedYellowKey = false;
    bool kickedCrate = false;
    bool claimedSoap = false;
    bool closeupWebShelf = false;
    bool collidedBird = false;

    Music bgm;
    Sound collectSound;
    Sound pageSound;
    Sound crushSound;
    Sound walkSound;
    Sound winSound;

    SceneID nextSceneID;
};

class Scene
{
protected:
    GameState   mGameState;
    Vector2     mOrigin;
    const char *mBGColourHexCode = "#000000";

public:
    Scene();
    Scene(Vector2 origin, const char *bgHexCode);

    virtual void initialise() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void shutdown() = 0;
    virtual void processInput() = 0;

    void setCloseupShelfAtoG(bool newVal) { 
        mGameState.closeupShelfAtoG = newVal; 
        if (newVal) {
            mGameState.shelfAtoG -> activate();
            mGameState.shelfX -> activate();
        }
        else {
            mGameState.shelfAtoG -> deactivate();
            mGameState.shelfX -> deactivate();
        }
    }
    void setCloseupShelfHtoM(bool newVal) { 
        mGameState.closeupShelfHtoM = newVal; 
        if (newVal) {
            mGameState.shelfHtoM -> activate();
            mGameState.shelfX -> activate();
        }
        else {
            mGameState.shelfHtoM -> deactivate();
            mGameState.shelfX -> deactivate();
        }
    }
    void setCloseupShelfNtoS(bool newVal) {
         mGameState.closeupShelfNtoS = newVal; 
         if (newVal) {
            mGameState.shelfNtoS -> activate();
            mGameState.shelfX -> activate();
        }
        else {
            mGameState.shelfNtoS -> deactivate();
            mGameState.shelfX -> deactivate();
        }
    }
    void setCloseupShelfTtoZ(bool newVal) {
         mGameState.closeupShelfTtoZ = newVal; 
        if (newVal) {
            mGameState.shelfTtoZ -> activate();
            mGameState.shelfX -> activate();
        }
        else {
            mGameState.shelfTtoZ -> deactivate();
            mGameState.shelfX -> deactivate();
        }
    }

    void setCloseupOpenBook(bool newVal){
        mGameState.closeupOpenBook = newVal;
        if (newVal){
            mGameState.openBook -> activate();
            mGameState.openBookX -> activate();
        }
        else{
            mGameState.openBook -> deactivate();
            mGameState.openBookX -> deactivate();
        }
    }

    void setCloseupWebShelf(bool newVal){
        mGameState.closeupWebShelf = newVal; 
        if (newVal) {
            mGameState.webShelf -> activate();
            mGameState.shelfX -> activate();
        }
        else {
            mGameState.webShelf -> deactivate();
            mGameState.shelfX -> deactivate();
        }
    }

    void claimRedKey(){
        mGameState.claimedRedKey = true;
        mGameState.redKey -> deactivate();
    }

    void claimYellowKey(){
        mGameState.claimedYellowKey = true;
        mGameState.yellowKey -> deactivate();
    }

    void claimGreenKey(){
        mGameState.claimedGreenKey = true;
        mGameState.greenKey -> deactivate();
    }

    void claimBlueKey(){
        mGameState.claimedBlueKey = true;
        mGameState.blueKey -> deactivate();
    }

    void claimSoap(){
        mGameState.claimedSoap = true;
        mGameState.soap -> deactivate();
    }

    GameState   getState()           const { return mGameState;       }
    Vector2     getOrigin()          const { return mOrigin;          }
    const char *getBGColourHexCode() const { return mBGColourHexCode; }
};

#endif // SCENE_H
