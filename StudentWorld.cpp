#include "StudentWorld.h"
#include "GameConstants.h"
#include <string>
#include <iomanip>
#include <sstream>
using namespace std;

GameWorld* createStudentWorld(string assetPath)
{
    return new StudentWorld(assetPath);
}

// Students:  Add code to this file, StudentWorld.h, Actor.h, and Actor.cpp

void StudentWorld::updateDisplayText () {
    int score = getScore();
    int level = getLevel();
    unsigned int bonus = getCurrentBonus();
    int livesLeft = getLives();
    double health = m_player->getHealth();
    int ammo = m_player->getAmmo();

   
    std::stringstream ss;

    ss << "Score: " << std::setw(7) << std::setfill('0') << score;
    ss << " Level: " << std::setw(2) << std::setfill('0') << level;
    ss << " Lives: " << std::setw(2) << std::setfill(' ') << livesLeft;
    ss << " Health: " << std::setw(3) << std::setfill(' ') << health << "%";
    ss << " Ammo: " << std::setw(3) << std::setfill(' ') << ammo;
    ss << " Bonus: " << std::setw(4) << std::setfill(' ') << bonus;
    

    std::string s = ss.str();
    setGameStatText(s);
}


StudentWorld::StudentWorld(string assetPath)
: GameWorld(assetPath), m_player(nullptr), m_bonus(1000), m_numOfCrystals(0)
{
}

StudentWorld::~StudentWorld()
{
    cleanUp();
}

int StudentWorld::init()
{
    int result = LoadLevel();
    resetBonus();
    
    if (result == -1)
        return GWSTATUS_LEVEL_ERROR;
    if (result == 1)
        return GWSTATUS_PLAYER_WON;
    if (result == 0)
        return GWSTATUS_CONTINUE_GAME;
    
    return GWSTATUS_LEVEL_ERROR;
}



int StudentWorld::move()
{
    updateDisplayText();
    
    if (m_player != nullptr)
        m_player->doSomething();

    for (size_t i = 0; i < m_actors.size(); i++) {
            Actor* currActor = m_actors[i];
            currActor->doSomething();
        }
        
    //remove dead actors
    removeDeadActors();
    
    //decrease bonus
    decBonus();
    
    
    if (m_player->playerDead()) {
        decLives();
        return GWSTATUS_PLAYER_DIED;
    }
    
    
    if (isLvlComplete()) {
        m_lvlComplete = false;
        increaseScore(getCurrentBonus());
        return GWSTATUS_FINISHED_LEVEL;
    }
    
    
    return GWSTATUS_CONTINUE_GAME;
}



void StudentWorld::cleanUp()
{
    for (vector<Actor*>::iterator p = m_actors.begin(); p != m_actors.end(); p++) {
        Actor* currActor = *p;
        delete currActor;
    }
    
    // Reset crystal counter
    resetCrystals();
    m_actors.clear();
    
    delete m_player;
    m_player = nullptr;
}


int StudentWorld::LoadLevel() {
    if (getLevel() > 99)
        return 1; //WON
    
    ostringstream oss;
    
    oss << "level" << setw(2) << setfill('0') << getLevel() << ".txt";
    
    string curLevel = oss.str();
    Level lev(assetPath());
    Level::LoadResult result = lev.loadLevel(curLevel);
    if (result == Level::load_fail_file_not_found ||
     result == Level:: load_fail_bad_format)
     return -1; // something bad happened!
    // otherwise the load was successful and you can access the
    // contents of the level – here’s an example
    
    for (int y = 0; y < VIEW_HEIGHT; y++) {
        for (int x = 0; x < VIEW_WIDTH; x++) {
            
            Level::MazeEntry item = lev.getContentsOf(x, y);
            
            switch (item) {
                case Level::player:
                    m_player = new Player(x, y, this);
                    break;
                case Level::crystal:
                    addActor(new Crystal(x, y, this));
                    m_numOfCrystals++;
                    break;
                case Level::wall:
                    addActor(new Wall(x, y, this));
                    break;
                case Level::exit:
                    addActor(new Exit(x, y, this));
                    break;
                case Level::extra_life:
                    addActor(new ExtraLifeGoodie(x, y, this));
                    break;
                case Level::ammo:
                    addActor(new AmmoGoodie(x, y, this));
                    break;
                case Level::restore_health:
                    addActor(new HealthGoodie(x, y, this));
                    break;
                case Level::marble:
                    addActor(new Marble(x, y, this));
                    break;
                case Level::pit:
                    addActor(new Pit(x, y, this));
                    break;
                case Level::horiz_ragebot:
                    // 0 indicates horizontal ragebot
                    addActor(new RageBot(x, y, this, 0));
                    break;
                case Level::vert_ragebot:
                    // 1 indicates vertical ragebot
                    addActor(new RageBot(x, y, this, 1));
                    break;
                case Level::thiefbot_factory:
                    addActor(new ThiefBotFactory(x, y, this, ThiefBotFactory::regular));
                    break;
                case Level::mean_thiefbot_factory:
                    addActor(new ThiefBotFactory(x, y, this, ThiefBotFactory::mean));
                    break;
                default:
                    break;
            }
            
        }
    }
    
    return 0;
}


void StudentWorld::addActor(Actor *a) {
    m_actors.push_back(a);
}


void StudentWorld::removeDeadActors() {
    vector<Actor*>::iterator p;
    
    for (p = m_actors.begin(); p != m_actors.end(); ) {
        Actor* currActor = *p;
        
        if (!currActor->isAlive()) {
            delete currActor;
            p = m_actors.erase(p);
        } else {
            p++;
        }
    }
}



bool StudentWorld::isObstacleAt(int x, int y) {
    for (vector<Actor*>::iterator p = m_actors.begin(); p != m_actors.end(); p++) {
        Actor* currActor = *p;
        
        if (currActor->getX() == x && currActor->getY() == y) {
            if (currActor->isObstacle())
                return true;
        }
            
    }
    
    return false;
}


bool StudentWorld::isActorAt(int x, int y) {
    
    for (vector<Actor*>::iterator p = m_actors.begin(); p != m_actors.end(); p++) {
        Actor* currActor = *p;
        
        if (currActor->getX() == x && currActor->getY() == y) {
            return true;
        }
            
    }
    
    return false;
}


//maybe want to use this function
Actor* StudentWorld::getActorAt(int x, int y) {
    for (vector<Actor*>::iterator p = m_actors.begin(); p != m_actors.end(); p++) {
        Actor* currActor = *p;
        
        if (currActor->getX() == x && currActor->getY() == y)
            return currActor;
    }
    
    return nullptr;
}


Actor* StudentWorld::getGoodieAt(int x, int y) {
    for (vector<Actor*>::iterator p = m_actors.begin(); p != m_actors.end(); p++) {
        Actor* currActor = *p;
        
        if (currActor->getX() == x && currActor->getY() == y)
            if (currActor->isStealable()) {
                return currActor;
            }
    }
    
    return nullptr;
}


bool StudentWorld::isThiefBotAt(int x, int y) {
    for (vector<Actor*>::iterator p = m_actors.begin(); p != m_actors.end(); p++) {
        Actor* currActor = *p;
        
        if (currActor->getX() == x && currActor->getY() == y)
            if (currActor->countsInFactoryCensus()) {
                return true;
            }
    }
    
    return false;
}


bool StudentWorld::canCharacterMoveTo(Actor* actor, int x, int y, int dx, int dy) {
    
    // if player is in spot
    if (isPlayerIn(x, y))
        return false;
    
    if (isThiefBotAt(x, y))
        return false;
    
    if (isActorAt(x, y)) {
        
        for (vector<Actor*>::iterator p = m_actors.begin(); p != m_actors.end(); p++) {
            Actor* currActor = *p;
            
            if (currActor->getX() == x && currActor->getY() == y) {
                
                // handle if actor is a marble
                if (currActor->canBePushed() && actor->canPushMarble()) {
                    if (canMarbleMove(x + dx, y + dy)) {
                        currActor->moveTo(x + dx, y + dy);
                        return true;
                    }
                }
                
                // can move if actor is goodie
                if (currActor->allowsCharacterCoLocation() && !currActor->isObstacle())
                    return true;
            }
        }
        
        // if actor in spot but not marble or goodie
        return false;
    }
    
    //no actor or player in spot
    return true;
    
}



bool StudentWorld::isPlayerIn(int x, int y) {
    if (m_player->getX() == x && m_player->getY() == y)
        return true;
    
    return false;
}


bool StudentWorld::canMarbleMove(int x, int y) {
    if (isActorAt(x, y)) {

        for (vector<Actor*>::iterator p = m_actors.begin(); p != m_actors.end(); p++) {
            Actor* currActor = *p;
            
            if (currActor->getX() == x && currActor->getY() == y) {
                if (currActor->swallowsMarble())
                    return true;
            }
        }

        return false;
    }

    return true;
}



bool StudentWorld::damageAtLocation(Actor *actor) {
    
    int actorX = actor->getX();
    int actorY = actor->getY();
    
    if (!isActorAt(actorX, actorY))
        return false;
    
    if (isPlayerIn(actorX, actorY)) {
        m_player->damage(2);
        actor->kill();
        return true;
    }
    
    if (isThiefBotAt(actorX, actorY)) {
        Actor* currActor = getActorAt(actorX, actorY);
        currActor->damage(2);
        actor->kill();
        return true;
    }
    
    for (vector<Actor*>::iterator p = m_actors.begin(); p != m_actors.end(); p++) {
        Actor* currActor = *p;
                
        if (currActor->getX() == actorX && currActor->getY() == actorY) {
            
            if (currActor->isObstacle() && !currActor->isDamageable()) {
                actor->kill();
                return false;
            }
            
            if (currActor->isDamageable()) {
                currActor->damage(2);
                
                if (currActor->getHitPoints() <= 0)
                    currActor->kill();
                
                actor->kill();
                return true;
            }
        }
        
    }
    
    return false;
}



void StudentWorld::swallowMarble(Actor* actor) {
    for (vector<Actor*>::iterator p = m_actors.begin(); p != m_actors.end(); p++) {
        Actor* currActor = *p;
        
        if (currActor->getX() == actor->getX() && currActor->getY() == actor->getY()) {
            if (currActor->canBePushed()) {
                actor->kill();
                currActor->kill();
                return;
            }
        }
       
    }
}



bool StudentWorld::clearPathToPlayer(Actor* actor, int robotX, int robotY, int dx, int dy) {
    
    int playerX = m_player->getX();
    int playerY = m_player->getY();
    
    // facing up
    if (dy == 1) {
        if (playerX == robotX && playerY > robotY) {
            for (int i = robotY + 1; i < playerY; i++) {
                if (isActorAt(robotX, i)) {
                    for (vector<Actor*>::iterator p = m_actors.begin(); p != m_actors.end(); p++) {
                        Actor* currActor = *p;
                        if (currActor->getX() == robotX && currActor->getY() == i) {
                            if (currActor->isObstacle())
                                return false;
                        }
                    }
                }
            }
            
            
            return true;
        }
    }
    
    // facing down
    if (dy == -1) {
        if (playerX == robotX && playerY < robotY) {
            for (int i = robotY - 1; i > playerY; i--) {
                if (isActorAt(robotX, i)) {
                    for (vector<Actor*>::iterator p = m_actors.begin(); p != m_actors.end(); p++) {
                        Actor* currActor = *p;
                        if (currActor->getX() == robotX && currActor->getY() == i) {
                            if (currActor->isObstacle())
                                return false;
                        }
                    }
                }
            }
            
            
            return true;
        }
    }
    
    // facing right
    if (dx == 1) {
        if (playerX > robotX && playerY == robotY) {
            for (int i = robotX + 1; i < playerX; i++) {
                if (isActorAt(i, robotY)) {
                    for (vector<Actor*>::iterator p = m_actors.begin(); p != m_actors.end(); p++) {
                        Actor* currActor = *p;
                        if (currActor->getX() == i && currActor->getY() == robotY) {
                            if (currActor->isObstacle())
                                return false;
                        }
                    }
                }
            }
            
            return true;
        }
        
    }
        
        
    // facing left
    if (dx == -1) {
        if (playerX < robotX && playerY == robotY) {
            for (int i = robotX - 1; i > playerX; i--) {
                if (isActorAt(i, robotY)) {
                    for (vector<Actor*>::iterator p = m_actors.begin(); p != m_actors.end(); p++) {
                        Actor* currActor = *p;
                        if (currActor->getX() == i && currActor->getY() == robotY) {
                            if (currActor->isObstacle())
                                return false;
                        }
                    }
                }
            }
            
            return true;
        }
    }

    return false;
}



bool StudentWorld::doFactoryCensus(int x, int y, int &count) {
    int minX = x - 3;
    int maxX = x + 3;
    int minY = y - 3;
    int maxY = y + 3;
    
    for (vector<Actor*>::iterator p = m_actors.begin(); p != m_actors.end(); p++) {
        Actor* currActor = *p;
        
        if (currActor->countsInFactoryCensus() && (currActor->getX() == x && currActor->getY() == y))
            return false;
        
        if (currActor->countsInFactoryCensus() && (currActor->getX() <= maxX && currActor->getX() >= minX) && (currActor->getY() <= maxY && currActor->getY() >= minY)) {
            count++;
        }
    }
    
    return true;
    
}
