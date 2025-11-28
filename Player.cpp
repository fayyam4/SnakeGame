#include "Player.h"


Player::Player(GameMechs* thisGMRef)
{
    mainGameMechsRef = thisGMRef;
    myDir = STOP;

    playerPosList = new objPosArrayList();

    objPos head(
        mainGameMechsRef->getBoardSizeX() / 2,
        mainGameMechsRef->getBoardSizeY() / 2,
        '*'
    );

    playerPosList->insertHead(head);
}


Player::~Player()
{
    delete playerPosList;
    playerPosList = nullptr;

}

objPosArrayList* Player::getPlayerPos() const
{
    return playerPosList;
}

void Player::updatePlayerDir()
{
    char input = mainGameMechsRef->getInput();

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
            mainGameMechsRef->setExitTrue();
            break;
    }

    mainGameMechsRef->clearInput();     
}

void Player::movePlayer()
{

    if (myDir == STOP)
        return;

    objPos head = playerPosList->getHeadElement();

    int x = head.pos->x;
    int y = head.pos->y;
    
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

    objPos newHead(x, y, '*');

    for (int i = 0; i < playerPosList->getSize(); i++)
    {
        if (playerPosList->getElement(i).isPosEqual(&newHead))
        {
            mainGameMechsRef->setLoseFlag();
            mainGameMechsRef->setExitTrue();
            return;
        }
    }

    objPos food = mainGameMechsRef->getFoodPos();

    if (newHead.isPosEqual(&food))
    {
        // Add head, DO NOT remove tail
        playerPosList->insertHead(newHead);
        mainGameMechsRef->incrementScore();

        // Generate new food that does not overlap snake
        mainGameMechsRef->generateFood(playerPosList);
    }
    else
    {
        // Normal movement
        playerPosList->insertHead(newHead);
        playerPosList->removeTail();
    }
}

// More methods to be added