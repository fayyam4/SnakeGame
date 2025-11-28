#include <iostream>
#include "MacUILib.h"
#include "objPos.h"
#include "GameMechs.h"
#include "Player.h"

GameMechs* gm;
Player* player;

using namespace std;

#define DELAY_CONST 100000

bool exitFlag;

void Initialize(void);
void GetInput(void);
void RunLogic(void);
void DrawScreen(void);
void LoopDelay(void);
void CleanUp(void);


int main(void)
{

    Initialize();

    while(!gm->getExitFlagStatus()) 
    {
        GetInput();
        RunLogic();
        DrawScreen();
        LoopDelay();
    }

    CleanUp();

}


void Initialize(void)
{
    MacUILib_init();
    MacUILib_clearScreen();

    gm = new GameMechs(30, 15);
    player = new Player(gm);

    objPos dummy;
    player->getPlayerPos(dummy);
    gm->generateFood(dummy);
}

void GetInput(void)
{
    if (MacUILib_hasChar())
    {
        gm->setInput(MacUILib_getChar());
    }
}

void RunLogic(void)
{
    player->updatePlayerDir();
    player->movePlayer();
}

void DrawScreen(void)
{
    MacUILib_clearScreen();

    int width = gm->getBoardSizeX();
    int height = gm->getBoardSizeY();

    objPos p;
    player->getPlayerPos(p);

    //Top border
    for (int x = 0; x < width; x++)
        MacUILib_printf("#");
    MacUILib_printf("\n");

    //Middle
    for (int y = 1; y < height - 1; y++)
    {
        MacUILib_printf("#");

        for (int x = 1; x < width - 1; x++)
        {
            objPos f = gm->getFoodPos();  // NEW

            if (x == p.pos->x && y == p.pos->y)
                MacUILib_printf("%c", p.getSymbol());
            else if (x == f.pos->x && y == f.pos->y)   // Draw food
                MacUILib_printf("%c", f.getSymbol());
            else
                MacUILib_printf(" ");
        }

        MacUILib_printf("#\n");
    }

    //Bottom border
    for (int x = 0; x < width; x++)
        MacUILib_printf("#");
    MacUILib_printf("\n");   
}

void LoopDelay(void)
{
    MacUILib_Delay(DELAY_CONST); // 0.1s delay
}


void CleanUp(void)
{
    MacUILib_clearScreen();

    if (gm->getLoseFlagStatus())
    {
        MacUILib_printf("GAME OVER! You collided with yourself.\n");
    }
    else
    {
        MacUILib_printf("Game exited safely.\n");
    }

    MacUILib_printf("Final Score: %d\n", gm->getScore());

    delete player;
    delete gm;

    MacUILib_uninit();
}
