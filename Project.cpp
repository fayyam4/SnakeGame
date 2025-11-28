#include <iostream>
#include "MacUILib.h"
#include "objPos.h"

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

    while(exitFlag == false)  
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

    exitFlag = false;
}

void GetInput(void)
{
   
}

void RunLogic(void)
{
    
}

void DrawScreen(void)
{
    MacUILib_clearScreen(); 
    objPos test1(5, 5, '*');
    objPos test2(10, 3, '@');
    objPos test3(15, 10, '$');

    int width = 30;
    int height = 15;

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
            if (x == test1.getObjPos().pos->x && y == test1.getObjPos().pos->y)
                MacUILib_printf("%c", test1.getSymbol());
            else if (x == test2.getObjPos().pos->x && y == test2.getObjPos().pos->y)
                MacUILib_printf("%c", test2.getSymbol());
            else if (x == test3.getObjPos().pos->x && y == test3.getObjPos().pos->y)
                MacUILib_printf("%c", test3.getSymbol());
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

    MacUILib_uninit();
}
