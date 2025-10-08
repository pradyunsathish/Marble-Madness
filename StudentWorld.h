#ifndef STUDENTWORLD_H_
#define STUDENTWORLD_H_

#include "GameWorld.h"
#include "Level.h"
#include "Actor.h"
#include <string>
#include <vector>

using namespace std;

// Students:  Add code to this file, StudentWorld.cpp, Actor.h, and Actor.cpp

class Actor;
class Player;


class StudentWorld : public GameWorld
{
public:
    StudentWorld(std::string assetPath);
    ~StudentWorld();
    virtual int init();
    virtual int move();
    virtual void cleanUp();
    
    //Init related functions
    bool isLvlComplete() const { return m_lvlComplete; }
    void levelComplete() { m_lvlComplete = true; }
    void removeDeadActors();
    void addActor(Actor* a);
    
    //Get at functions
    Player* getPlayer() const { return m_player; }
    Actor* getActorAt(int x, int y);
    Actor* getGoodieAt(int x, int y);
    
    // Check at functions
    bool isActorAt(int x, int y);
    bool isPlayerIn(int x, int y);
    bool isThiefBotAt(int x, int y);
    bool isObstacleAt(int x, int y);
    
    //Bonus functions
    int getCurrentBonus() const {return m_bonus;}
    void decBonus() { if(getCurrentBonus() > 0) m_bonus--;}
    void resetBonus() { m_bonus = 1000; }
    
    //Crystal functions
    bool crystalsLeft() const { if (m_numOfCrystals <= 0) return false; return true; }
    void decNumOfCrystals() { m_numOfCrystals--; }
    void resetCrystals() { m_numOfCrystals = 0; }
    
    //Marble functions
    bool canMarbleMove(int x, int y);
    void swallowMarble(Actor* actor);
   
    //Check move functions
    bool canCharacterMoveTo(Actor* actor, int x, int y, int dx, int dy);
    
    //Other
    bool damageAtLocation(Actor* actor);
    bool clearPathToPlayer(Actor* actor, int robotX, int robotY, int dx, int dy);
    bool doFactoryCensus(int x, int y, int& count);

private:
    Player* m_player;
    vector<Actor*> m_actors;
    
    bool m_lvlComplete;
    int m_numOfCrystals;
    int m_bonus;
    
    int LoadLevel();
    void updateDisplayText();
    
};

#endif // STUDENTWORLD_H_
