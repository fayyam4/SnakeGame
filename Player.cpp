#include "Player.h"


Player::Player(GameMechs* thisGMRef)
{
    mainGameMechsRef = thisGMRef;
    myDir = STOP;

    playerPosList = new objPosArrayList(); //Snake body, dynamic list

    objPos head(
        mainGameMechsRef->getBoardSizeX() / 2, //Starts in the middle
        mainGameMechsRef->getBoardSizeY() / 2,
        '*'
    );

    playerPosList->insertHead(head); //Add head for start
}


Player::~Player()
{
    delete playerPosList; //Free snake body list
    playerPosList = nullptr;

}

objPosArrayList* Player::getPlayerPos() const
{
    return playerPosList; //Return full snake body
}

void Player::updatePlayerDir()
{
    char input = mainGameMechsRef->getInput();
    //Direction state machine, won't go opposite direction
    switch (input)
    {
        case 'w': case 'W':
            if (myDir != DOWN) myDir = UP;
            break;

        case 's': case 'S':
            if (myDir != UP) myDir = DOWN;
            break;

        case 'a': case 'A':
            if (myDir != RIGHT) myDir = LEFT;
            break;

        case 'd': case 'D':
            if (myDir != LEFT) myDir = RIGHT;
            break;

        case 'q': case 'Q':
            mainGameMechsRef->setExitTrue(); //Game quit
            break;
    }

    mainGameMechsRef->clearInput(); //Input processed, clear
}

void Player::movePlayer()
{

    if (myDir == STOP)
        return; //Do nothing if not moving

    objPos head = playerPosList->getHeadElement(); //Get current location of head

    int x = head.pos->x;
    int y = head.pos->y;
    
    //Move head based on direction
    switch (myDir)
    {
        case UP:    y--; break;
        case DOWN:  y++; break;
        case LEFT:  x--; break;
        case RIGHT: x++; break;
        case STOP:  return;
    }

    //Wraparound logic
    if (x <= 0) x = mainGameMechsRef->getBoardSizeX() - 2;
    if (x >= mainGameMechsRef->getBoardSizeX() - 1) x = 1;
    if (y <= 0) y = mainGameMechsRef->getBoardSizeY() - 2;
    if (y >= mainGameMechsRef->getBoardSizeY() - 1) y = 1;

    objPos newHead(x, y, '*'); //New head position

    //Self collision
    for (int i = 0; i < playerPosList->getSize(); i++)
    {
        if (playerPosList->getElement(i).isPosEqual(&newHead))
        {
            mainGameMechsRef->setLoseFlag(); //Snake runs into its own body
            mainGameMechsRef->setExitTrue();
            return;
        }
    }

    //Snake eating
    objPos food = mainGameMechsRef->getFoodPos();

    if (newHead.isPosEqual(&food))
    {
        playerPosList->insertHead(newHead); //Add to snake head to grow it
        mainGameMechsRef->incrementScore(); //Increase score
        mainGameMechsRef->generateFood(playerPosList); //Make new food where snake is not
    }
    else
    {
        playerPosList->insertHead(newHead); //Normal movement
        playerPosList->removeTail(); //Shrink tail
    }
}

// More methods to be added