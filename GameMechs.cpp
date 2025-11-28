#include "GameMechs.h"

GameMechs::GameMechs()
{
    input = 0;
    exitFlag = false;
    loseFlag = false;
    score = 0;
    boardSizeX = 30;
    boardSizeY = 15;

    foodPos.setObjPos(0, 0, 'o');
}

GameMechs::GameMechs(int boardX, int boardY)
{
    input = 0;
    exitFlag = false;
    loseFlag = false;
    score = 0;
    boardSizeX = boardX;
    boardSizeY = boardY;

    foodPos.setObjPos(0, 0, 'o');

}

// do you need a destructor?

bool GameMechs::getExitFlagStatus() const
{
    return exitFlag;
}

bool GameMechs::getLoseFlagStatus() const
{
    return loseFlag;
}
    

char GameMechs::getInput() const
{
    return input;
}

int GameMechs::getScore() const
{
    return score;
}

void GameMechs::incrementScore()
{
    score++;
}

int GameMechs::getBoardSizeX() const
{
    return boardSizeX;
}

int GameMechs::getBoardSizeY() const
{
    return boardSizeY;
}


void GameMechs::setExitTrue()
{
    exitFlag = true;
}

void GameMechs::setLoseFlag()
{
    loseFlag = true;
}

void GameMechs::setInput(char this_input)
{
    input = this_input;
}

void GameMechs::clearInput()
{
    input = 0;
}

// More methods should be added here

void GameMechs::generateFood(objPos blockOff)
{
    int xRange = boardSizeX - 2;
    int yRange = boardSizeY - 2;

    int newX, newY;

    do
    {
        newX = (rand() % xRange) + 1;
        newY = (rand() % yRange) + 1;
    }
    while (newX == blockOff.pos->x && newY == blockOff.pos->y); 

    foodPos.setObjPos(newX, newY, 'o');

}

objPos GameMechs::getFoodPos() const
    {
        return foodPos;
    }

GameMechs::~GameMechs()
{

}