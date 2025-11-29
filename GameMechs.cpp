#include "GameMechs.h"

GameMechs::GameMechs()
{
    input = 0;
    exitFlag = false;
    loseFlag = false;
    score = 0;
    boardSizeX = 30;
    boardSizeY = 15;

    foodPos.setObjPos(0, 0, 'o'); //Initialize food location, food will look like: o
}

GameMechs::GameMechs(int boardX, int boardY)
{
    input = 0;
    exitFlag = false;
    loseFlag = false;
    score = 0;
    boardSizeX = boardX;
    boardSizeY = boardY;

    foodPos.setObjPos(0, 0, 'o'); //Initialize

}

// do you need a destructor? no, no heap allocation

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

void GameMechs::generateFood(objPosArrayList* snakeBody)
//Ensure food doesn't spawn where player is
{
    int xRange = boardSizeX - 2;
    int yRange = boardSizeY - 2;

    int newX, newY;
    bool conflict;

    do
    {
        conflict = false;

        newX = (rand() % xRange) + 1; //Random x within borders
        newY = (rand() % yRange) + 1; //Random y within borders

        //Check for collision with snake body
        for (int i = 0; i < snakeBody->getSize(); i++)
        {
            objPos segment = snakeBody->getElement(i);

            if (segment.pos->x == newX && segment.pos->y == newY)
            {
                conflict = true; //If collision occurs, redo
                break;
            }
        }
    }
    while (conflict);

    foodPos.setObjPos(newX, newY, 'o'); //Place food
}

objPos GameMechs::getFoodPos() const
    {
        return foodPos; //Return copy of food location
    }

GameMechs::~GameMechs()
{

}