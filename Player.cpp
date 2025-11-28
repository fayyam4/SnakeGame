#include "Player.h"


Player::Player(GameMechs* thisGMRef)
{
    mainGameMechsRef = thisGMRef;
    myDir = STOP;

    playerPos.setObjPos(
        mainGameMechsRef->getBoardSizeX() / 2,
        mainGameMechsRef->getBoardSizeY() / 2,
        '*'
    );
}


Player::~Player()
{
    // delete any heap members here
}

void Player::getPlayerPos(objPos &returnPos) const
{
    returnPos = playerPos;
}

void Player::updatePlayerDir()
{
    char input = mainGameMechsRef->getInput();

    switch (input)
    {
        case 'w':
        case 'W':
            if (myDir != DOWN) myDir = UP;
            break;

        case 's':
        case 'S':
            if (myDir != UP) myDir = DOWN;
            break;

        case 'a':
        case 'A':
            if (myDir != RIGHT) myDir = LEFT;
            break;

        case 'd':
        case 'D':
            if (myDir != LEFT) myDir = RIGHT;
            break;

        case 'q':
        case 'Q':
            mainGameMechsRef->setExitTrue();
            break;
        
        case 'p':  
        case 'P':
            mainGameMechsRef->incrementScore();
            break;

        case 'f':
        case 'F':
        {
            objPos head;
            getPlayerPos(head);
            mainGameMechsRef->generateFood(head);
            break;
        }

        case 'l':
        case 'L':
            mainGameMechsRef->setLoseFlag();
            mainGameMechsRef->setExitTrue();
            break;
            }

   //clear after processing
    mainGameMechsRef->clearInput();       
}

void Player::movePlayer()
{
    int x = playerPos.pos->x;
    int y = playerPos.pos->y;

    switch (myDir)
    {
        case UP:    y--; break;
        case DOWN:  y++; break;
        case LEFT:  x--; break;
        case RIGHT: x++; break;
        case STOP:  return;
    }

    // Wraparound logic
    if (x <= 0) x = mainGameMechsRef->getBoardSizeX() - 2;
    if (x >= mainGameMechsRef->getBoardSizeX() - 1) x = 1;
    if (y <= 0) y = mainGameMechsRef->getBoardSizeY() - 2;
    if (y >= mainGameMechsRef->getBoardSizeY() - 1) y = 1;

    playerPos.setObjPos(x, y, '*');
}

// More methods to be added