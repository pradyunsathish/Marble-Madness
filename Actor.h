#ifndef ACTOR_H_
#define ACTOR_H_

#include "GraphObject.h"
#include "StudentWorld.h"

// Students:  Add code to this file, Actor.cpp, StudentWorld.h, and StudentWorld.cpp

class StudentWorld;


// ACTOR DECLARATION
class Actor : public GraphObject {
public:
    Actor(int imageID, int startX, int startY, StudentWorld* world, int hitPoints = 0, int startDir = none)
          : GraphObject(imageID, startX, startY), m_alive(true), m_world(world), m_hitPoints(hitPoints)
    {}
    
    virtual void doSomething() = 0;
    
    StudentWorld* getWorld() const { return m_world; }
    
    bool isAlive() const { return m_alive; }
    void kill() { setVisible(false); m_alive = false; }
    
    virtual int getHitPoints() const { return m_hitPoints; }
    virtual void setHitPoints(int amt) { m_hitPoints = amt; }
    virtual void decHitPoints(int amt) { m_hitPoints -= amt; }
    virtual void damage(int amt) {}
    virtual void stolenStatus(bool state) {}
    
    virtual bool swallowsMarble() const { return false; }
    virtual bool canBePushed() const { return false; }
    virtual bool allowsCharacterCoLocation() const { return false; }
    virtual bool isDamageable() const { return false; }
    virtual bool canPushMarble() const { return false; }
    virtual bool countsInFactoryCensus() const { return false; }
    virtual bool isStealable() const { return false; }
    virtual bool isObstacle() const { return false; }
    
private:
    bool m_alive;
    StudentWorld* m_world;
    
    int m_hitPoints;
};



// CHARACTER DECLARATION
class Character : public Actor {
public:
    Character(int imageID, int startX, int startY, StudentWorld* world, int hitPoints)
    : Actor(imageID, startX, startY, world, hitPoints) {
        setVisible(true);
    }
    
    bool shootPea();
    bool clearPathToPlayer();
    
    virtual bool needsClearPath() const { return false; }
    virtual bool isDamageable() const { return true; }
    virtual int shootingSound() const = 0;
    
};




// PLAYER DECLARATION
class Player : public Character {
public:
    Player(int startX, int startY, StudentWorld* world)
        : Character(IID_PLAYER, startX, startY, world, 20) {
            setDirection(right);
        }
    
    virtual void doSomething();
    
    bool playerDead() { if (isAlive()) return false; return true; }
    int getAmmo() const { return m_ammo; }
    void increaseAmmo(int amt) { m_ammo += amt; }
    double getHealth() { double pct = (getHitPoints()/20.0) * 100.0; return pct; }
    
    virtual bool canPushMarble() const { return true; }
    virtual void damage(int amt);
    virtual int shootingSound() const { return SOUND_PLAYER_FIRE; }
    
private:
    int m_ammo = 20;
};







// ROBOT DECLARATION
class Robot : public Character {
public:
    Robot(int imageID, int startX, int startY, StudentWorld* world, int hitPoints, int score)
    : Character(imageID, startX, startY, world, hitPoints), m_score(score) {
        setVisible(true);
    }
    
    virtual void doSomething();
    
    virtual void robotAction() = 0;
    virtual void damage(int amt);
    virtual void dropGoodie() {}
    virtual bool isObstacle() const { return true; }
    virtual bool needsClearPath() const { return true; }
    virtual int shootingSound() const { return SOUND_ENEMY_FIRE; }
    
protected:
    void shoot(int x, int y, StudentWorld* world, int dir);
    
private:
    int m_score;
    int ticksPassed;
};



// RAGEBOT DECLARATION
class RageBot : public Robot {
public:
    RageBot(int startX, int startY, StudentWorld* world, int dir)
    : Robot(IID_RAGEBOT, startX, startY, world, 10, 100) {
        // dir is 0 or 1
        // horizontal is dir == 0
        // vertical is
        if (dir == 0)
            setDirection(right);
        else
            setDirection(down);
    }
    
    virtual void robotAction();
};



// THIEFBOT IMPLEMENTATIONS
class ThiefBot : public Robot {
public:
    ThiefBot(int imageID, int startX, int startY, StudentWorld* world, int hitPoints, int score)
    : Robot(imageID, startX, startY, world, hitPoints, score), distBeforeTurn((rand() % 6) + 1), hasGoodie(false), m_stolenGoodie(nullptr) {
        setDirection(right);
    }

    virtual bool countsInFactoryCensus() const { return true; }
    
protected:
    void pickUpGoodie();
    void dropGoodie();
    void moveThiefBot();
    bool canThiefBotMove();
    bool hasNotMovedDistanceBeforeTurn() const { return distBeforeTurn > 0; }
    
private:
    int distBeforeTurn;
    bool hasGoodie;
    Actor* m_stolenGoodie;
};


// REGULAR THIEFBOT DECLARATION
class RegularThiefBot : public ThiefBot {
public:
    RegularThiefBot(int startX, int startY, StudentWorld* world)
    : ThiefBot(IID_THIEFBOT, startX, startY, world, 5, 10) {}
    
    virtual void robotAction();
};


// MEAN THIEFBOT DECLARATION
class MeanThiefBot : public ThiefBot {
public:
    MeanThiefBot(int startX, int startY, StudentWorld* world)
    : ThiefBot(IID_MEAN_THIEFBOT, startX, startY, world, 8, 20) {}
    
    virtual void robotAction();
};




// THIEFBOT FACTORY DECLARATION
class ThiefBotFactory : public Actor {
public:
    enum BotType {regular, mean};
    
    ThiefBotFactory(int startX, int startY, StudentWorld* world, BotType type)
    : Actor(IID_ROBOT_FACTORY, startX, startY, world), typeOfThiefBot(type) {}
    
    virtual void doSomething();
    virtual bool isObstacle() const { return true; }
    
    BotType getFactoryType() const { return typeOfThiefBot; }
    
private:
    BotType typeOfThiefBot;
};





// CONSUMABLE DECLARATION
class Consumable : public Actor {
public:
    Consumable(int imageID, int startX, int startY, StudentWorld* world, int score)
    : Actor(imageID, startX, startY, world), m_score(score) {
        setVisible(true);
    }
    
    virtual void doSomething();
    
    virtual bool allowsCharacterCoLocation() const { return true; }
    int getScore() const { return m_score; }
    
    virtual bool hasGoodieBeenStolen() const { return false; }
private:
    int m_score;
    
    virtual void doSpecific() = 0;
};



// CRYSTAL DECLARATION
class Crystal : public Consumable {
public:
    Crystal(int startX, int startY, StudentWorld* world)
    : Consumable(IID_CRYSTAL, startX, startY, world, 50) {}
    
private:
    virtual void doSpecific();
};



// GOODIE DECLARATION
class Goodie : public Consumable {
public:
    Goodie(int imageID, int startX, int startY, StudentWorld* world, int score)
    : Consumable(imageID, startX, startY, world, score), isStolen(false) {}
    
    virtual bool isStealable() const { return true; }
    virtual bool hasGoodieBeenStolen() const { return isStolen; }
    virtual void stolenStatus(bool state);
    
private:
    bool isStolen;
};


// EXTRA LIFE DECLARATION
class ExtraLifeGoodie : public Goodie {
public:
    ExtraLifeGoodie(int startX, int startY, StudentWorld* world)
    : Goodie(IID_EXTRA_LIFE, startX, startY, world, 1000) {}
    
private:
    virtual void doSpecific();
};


// HEALTH DECLARATION
class HealthGoodie : public Goodie {
public:
    HealthGoodie(int startX, int startY, StudentWorld* world)
    : Goodie(IID_RESTORE_HEALTH, startX, startY, world, 500) {}
    
private:
    virtual void doSpecific();
};


// AMMO DECLARATION
class AmmoGoodie : public Goodie {
public:
    AmmoGoodie(int startX, int startY, StudentWorld* world)
    : Goodie(IID_AMMO, startX, startY, world, 100) {}
    
private:
    virtual void doSpecific();
};





// EXIT DECLARATION
class Exit : public Actor {
public:
    Exit(int startX, int startY, StudentWorld* world)
    : Actor(IID_EXIT, startX, startY, world), exitVisible(false) {
        setVisible(false);
    }
    
    virtual void doSomething();
    virtual bool allowsCharacterCoLocation() const { return true; }
    
private:
    bool exitVisible;
};




// WALL DECLARATION
class Wall : public Actor {
public:
    Wall(int startX, int startY, StudentWorld* world)
        : Actor(IID_WALL, startX, startY, world) {
            setVisible(true);
        }
    
    // Does nothing
    virtual void doSomething()
    {}
    
    virtual bool isObstacle() const { return true; }
};





// MARBLE DECLARATION
class Marble : public Actor {
public:
    Marble(int startX, int startY, StudentWorld* world)
    : Actor(IID_MARBLE, startX, startY, world, 10) {
        setVisible(true);
    }
    
    // Does nothing
    virtual void doSomething()
    {}

    virtual bool canBePushed() const { return true; }
    virtual bool isDamageable() const { return true; }
    virtual bool isObstacle() const { return true; }
    
    virtual void damage(int amt)
    { decHitPoints(amt); if(getHitPoints() <= 0) kill(); }
};





// PEA DECLARATION
class Pea : public Actor {
public:
    Pea(int startX, int startY, StudentWorld* world, int startDir)
    : Actor(IID_PEA, startX, startY, world), justCreated(true) {
        setVisible(true);
        setDirection(startDir);
    }
    
    virtual void doSomething();
    virtual bool allowsCharacterCoLocation() const { return true; }
    
private:
    bool justCreated;
};





// PIT DECLARATION
class Pit : public Actor {
public:
    Pit(int startX, int startY, StudentWorld* world)
    : Actor(IID_PIT, startX, startY, world) {
        setVisible(true);
    }
    
    virtual void doSomething();
    
    virtual bool swallowsMarble() const { return true; }
    virtual bool isNotObstruction() const { return true; }
};



#endif // ACTOR_H_
