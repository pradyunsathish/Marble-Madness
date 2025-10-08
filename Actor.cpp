#include "Actor.h"
#include "StudentWorld.h"
#include <cstdlib>

// Students:  Add code to this file, Actor.h, StudentWorld.h, and StudentWorld.cpp


// CHARACTER IMPLEMENTATION
bool Character::shootPea() {
    int x = getX();
    int y = getY();
    int dir = getDirection();
    
    switch (dir) {
        case up:
            y++;
            break;
        case down:
            y--;
            break;
        case right:
            x++;
            break;
        case left:
            x--;
            break;
    }
    
    if (needsClearPath()) {
        if (clearPathToPlayer()) {
            getWorld()->addActor(new Pea(x, y, getWorld(), getDirection()));
            getWorld()->playSound(shootingSound());
            return true;
        }
    }
    
    getWorld()->addActor(new Pea(x, y, getWorld(), getDirection()));
    getWorld()->playSound(shootingSound());
    
    return true;
}


bool Character::clearPathToPlayer() {
    int x = getX();
    int y = getY();
    int dir = getDirection();
    
    switch (dir) {
        case up:
            y++;
            while (!getWorld()->isObstacleAt(x, y))
                y++;
            break;
        case down:
            y--;
            while (!getWorld()->isObstacleAt(x, y))
                y--;
            break;
        case right:
            x++;
            while (!getWorld()->isObstacleAt(x, y))
                x++;
            break;
        case left:
            x--;
            while (!getWorld()->isObstacleAt(x, y))
                x--;
            break;
    }
    
    if ((getWorld()->getPlayer()->getX() == x) && (getWorld()->getPlayer()->getY() == y))
        return true;
    
    return false;
}




// PLAYER IMPLEMENTATION
void Player::doSomething() {
    if (!isAlive())
        return;
    
    int dir;
    if(getWorld()->getKey(dir)) {
        switch (dir) {
            case KEY_PRESS_ESCAPE:
                kill();
            case KEY_PRESS_UP:
                setDirection(up);
                if(getWorld()->canCharacterMoveTo(this, getX(), getY() + 1, 0, 1))
                    moveTo(getX(), getY() + 1);
                break;
            case KEY_PRESS_DOWN:
                setDirection(down);
                if(getWorld()->canCharacterMoveTo(this, getX(), getY() - 1, 0, -1))
                    moveTo(getX(), getY() - 1);
                break;
            case KEY_PRESS_RIGHT:
                setDirection(right);
                if(getWorld()->canCharacterMoveTo(this, getX() + 1, getY(), 1, 0))
                    moveTo(getX() + 1, getY());
                break;
            case KEY_PRESS_LEFT:
                setDirection(left);
                if(getWorld()->canCharacterMoveTo(this, getX() - 1, getY(), -1, 0))
                    moveTo(getX() - 1, getY());
                break;
            case KEY_PRESS_SPACE:
                if (m_ammo > 0) {
                    if (shootPea())
                        m_ammo--;
                }
                break;
        }
    }
    
}

void Player::damage(int amt) {
    decHitPoints(amt);
    
    if (getHitPoints() <= 0) {
        getWorld()->playSound(SOUND_PLAYER_DIE);
        kill();
    } else {
        getWorld()->playSound(SOUND_PLAYER_IMPACT);
    }
}





// EXIT IMPLEMENTATION
void Exit::doSomething() {
    if (!getWorld()->crystalsLeft()) {
        setVisible(true);
        exitVisible = true;
    }
    
    if (getWorld()->isPlayerIn(getX(), getY()) && exitVisible) {
        getWorld()->playSound(SOUND_FINISHED_LEVEL);
        getWorld()->increaseScore(2000);
        getWorld()->levelComplete();
    }
    
}




//CONSUMABLE IMPLEMENTATIONS
void Consumable::doSomething() {
    if (!isAlive())
        return;
    
    if (getWorld()->isPlayerIn(getX(), getY()) && !hasGoodieBeenStolen()) {
        doSpecific();
        getWorld()->increaseScore(getScore());
        getWorld()->playSound(SOUND_GOT_GOODIE);
        kill();
    }
}


void Goodie::stolenStatus(bool state) {
    isStolen = state;
    
    if (state)
       setVisible(false);
    else
       setVisible(true);
}



void Crystal::doSpecific() {
    getWorld()->decNumOfCrystals();
}


void ExtraLifeGoodie::doSpecific() {
    getWorld()->incLives();
}

void HealthGoodie::doSpecific() {
    Player* player = getWorld()->getPlayer();
    player->setHitPoints(20);
}

void AmmoGoodie::doSpecific() {
    Player* player = getWorld()->getPlayer();
    player->increaseAmmo(20);
}






//PEA IMPLEMENTATION
void Pea::doSomething() {
    if (!isAlive())
        return;

    if (justCreated) {
        justCreated = false;
        return;
    }

    // check for actors and damage
    if (getWorld()->damageAtLocation(this)) {
        return;
    }

    // move pea
    switch (getDirection()) {
        case up:
            moveTo(getX(), getY() + 1);
            break;
        case down:
            moveTo(getX(), getY() - 1);
            break;
        case right:
            moveTo(getX() + 1, getY());
            break;
        case left:
            moveTo(getX() - 1, getY());
            break;
    }
    

    // check for actors again and damage
    getWorld()->damageAtLocation(this);

}






// PIT IMPLEMENTATION
void Pit::doSomething() {
    if(!isAlive())
        return;
    
    // if no actors at same spot
    if (!getWorld()->isActorAt(getX(), getY()))
        return;
    
    getWorld()->swallowMarble(this);
}





// ROBOT IMPLEMENTATIONS
void Robot::damage(int amt) {
    decHitPoints(amt);
    
    if (getHitPoints() <= 0) {
        dropGoodie();
        getWorld()->playSound(SOUND_ROBOT_DIE);
        getWorld()->increaseScore(m_score);
        kill();
    } else {
        getWorld()->playSound(SOUND_ROBOT_IMPACT);
    }
    
}


void Robot::shoot(int x, int y, StudentWorld* world, int dir) {
    getWorld()->addActor(new Pea(x, y, world, dir));
    getWorld()->playSound(SOUND_ENEMY_FIRE);
}


void Robot::doSomething() {
    if (!isAlive())
        return;
    
    int ticks = (28 - getWorld()->getLevel()) / 4;
    
    if (ticks < 3)
        ticks = 3;
    
    if ((ticksPassed/ticks) == 1)
        ticks = 0;
    
    ticksPassed++;
    
    if (ticks == ticksPassed) {
        robotAction();
        ticksPassed = 0;
        return;
    }
}





// RAGEBOT IMPLEMENTATIONS
void RageBot::robotAction() {
    
    switch (getDirection()) {
        case up:
            if (getWorld()->clearPathToPlayer(this, getX(), getY(), 0, 1)) {
                shoot(getX(), getY() + 1, getWorld(), up);
            } else if (getWorld()->canCharacterMoveTo(this, getX(), getY() + 1, 0, 1)) {
                moveTo(getX(), getY() + 1);
            } else {
                setDirection(down);
            }
            break;
        case down:
            if (getWorld()->clearPathToPlayer(this, getX(), getY(), 0, -1)) {
                shoot(getX(), getY() - 1, getWorld(), down);
            } else if (getWorld()->canCharacterMoveTo(this, getX(), getY() - 1, 0, -1)) {
                moveTo(getX(), getY() - 1);
            } else {
                setDirection(up);
            }
            break;
        case right:
            if (getWorld()->clearPathToPlayer(this, getX(), getY(), 1, 0)) {
                shoot(getX() + 1, getY(), getWorld(), right);
            } else if (getWorld()->canCharacterMoveTo(this, getX() + 1, getY(), 1, 0)) {
                moveTo(getX() + 1, getY());
            } else {
                setDirection(left);
            }
            break;
        case left:
            if (getWorld()->clearPathToPlayer(this, getX(), getY(), -1, 0)) {
                shoot(getX() - 1, getY(), getWorld(), left);
            } else if (getWorld()->canCharacterMoveTo(this, getX() - 1, getY(), -1, 0)) {
                moveTo(getX() - 1, getY());
            } else {
                    setDirection(right);
            }
            break;
    }
}




// THIEFBOT IMPLEMENTATIONS
void ThiefBot::pickUpGoodie() {
    Actor* goodie = getWorld()->getGoodieAt(getX(), getY());
    
    if (goodie != nullptr) {
        m_stolenGoodie = goodie;
        m_stolenGoodie->stolenStatus(true);
        hasGoodie = true;
        getWorld()->playSound(SOUND_ROBOT_MUNCH);
    }
}


void ThiefBot::dropGoodie() {
    if (hasGoodie) {
        m_stolenGoodie->stolenStatus(false);
        m_stolenGoodie->moveTo(getX(), getY());
        hasGoodie = false;
    }
}


bool ThiefBot::canThiefBotMove() {
   
    switch (getDirection()) {
        case up:
            if (getWorld()->canCharacterMoveTo(this, getX(), getY() + 1, 0, 1)) {
                moveTo(getX(), getY() + 1);
                distBeforeTurn--;
                return true;
            }
            break;
        case down:
            if (getWorld()->canCharacterMoveTo(this, getX(), getY() - 1, 0, -1)) {
                moveTo(getX(), getY() - 1);
                distBeforeTurn--;
                return true;
            }
            break;
        case right:
            if (getWorld()->canCharacterMoveTo(this, getX() + 1, getY(), 1, 0)) {
                moveTo(getX() + 1, getY());
                distBeforeTurn--;
                return true;
            }
            break;
        case left:
            if (getWorld()->canCharacterMoveTo(this, getX() - 1, getY(), -1, 0)) {
                moveTo(getX() - 1, getY());
                distBeforeTurn--;
                return true;
            }
            break;
    }
    
    return false;
    
}


void ThiefBot::moveThiefBot() {
    
    if (getWorld()->getGoodieAt(getX(), getY()) != nullptr && !hasGoodie) {
        int randNum = (rand() % 10) + 1;
        if (randNum == 1) {
            pickUpGoodie();
            return;
        }
    }
    
    if (hasNotMovedDistanceBeforeTurn()) {
        if (canThiefBotMove()) {
            return;
        }
    }
    
    distBeforeTurn = (rand() % 6) + 1;
    int randDirection = (rand() % 4) + 1;
    
    int first = 0;
    int second = 0;
    int third = 0;
    
    for (int i = 0; i < 4; i++) {
        
        while (randDirection == first || randDirection == second || randDirection == third) {
            randDirection = (rand() % 4) + 1;
        }
        
        switch (randDirection) {
            case 1:
                setDirection(up);
                break;
            case 2:
                setDirection(down);
                break;
            case 3:
                setDirection(right);
                break;
            case 4:
                setDirection(left);
                break;
        }
        
        if (canThiefBotMove())
            return;
        
        if (i == 0)
            first = randDirection;
        else if (i == 1)
            second = randDirection;
        else if (i == 2)
            third = randDirection;
        
        randDirection = rand() % 4 + 1;
    }
    
}

// REGULAR THIEFBOT IMPLEMENTATION
void RegularThiefBot::robotAction() {
    moveThiefBot();
}


// MEAN THIEFBOT IMPLEMENTATION
void MeanThiefBot::robotAction() {
    
    switch (getDirection()) {
        case up:
            if (getWorld()->clearPathToPlayer(this, getX(), getY(), 0, 1))
                shoot(getX(), getY() + 1, getWorld(), up);
            else
                moveThiefBot();
            break;
        case down:
            if (getWorld()->clearPathToPlayer(this, getX(), getY(), 0, -1))
                shoot(getX(), getY() - 1, getWorld(), down);
            else
                moveThiefBot();
            break;
        case right:
            if (getWorld()->clearPathToPlayer(this, getX(), getY(), 1, 0))
                shoot(getX() + 1, getY(), getWorld(), right);
            else
                moveThiefBot();
            break;
        case left:
            if (getWorld()->clearPathToPlayer(this, getX(), getY(), -1, 0))
                shoot(getX() - 1, getY(), getWorld(), left);
            else
                moveThiefBot();
            break;
    }
    
}



// THIEFBOT FACTORY IMPLEMENTATION
void ThiefBotFactory::doSomething() {
    
    int count;
    
    if (getWorld()->doFactoryCensus(getX(), getY(), count) && count < 3) {
        int randNum = (rand() % 50) + 1;
        
        if (randNum == 1) {
            if (typeOfThiefBot == regular) {
                getWorld()->addActor(new RegularThiefBot(getX(), getY(), getWorld()));
            } else {
                if (typeOfThiefBot == mean) {
                    getWorld()->addActor(new MeanThiefBot(getX(), getY(), getWorld()));
                }
            }
        }
    }
    
}
