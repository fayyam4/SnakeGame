#include "objPos.h"

objPos::objPos()
{
    pos = new Pos;
    pos->x = 0;
    pos->y = 0;
    symbol = 0; //NULL
}

objPos::objPos(int xPos, int yPos, char sym)
{
    pos = new Pos;
    pos->x = xPos;
    pos->y = yPos;
    symbol = sym;
}

// Respect the rule of six / minimum four
// [TODO] Implement the missing special member functions to meet the minimum four rule

//Copy constructor
objPos::objPos(const objPos &source)
{
    pos = new Pos;
    pos->x = source.pos->x;
    pos->y = source.pos->y;
    symbol = source.symbol;
}

//Destructor
objPos::~objPos()
{
    delete pos;
    pos = 0;
}

//Copy assignment operator
objPos& objPos::operator=(const objPos &source)
{
    if (this == &source)
        return *this;

    pos->x = source.pos->x;
    pos->y = source.pos->y;
    symbol = source.symbol;

    return *this;
}

//Move constructor, might not need later
/*objPos::objPos(objPos &&source) noexcept
{
    pos = source.pos;
    symbol = source.symbol;

    source.pos = nullptr;
    source.symbol = 0;
}

//Move assignment operator
objPos& objPos::operator=(objPos &&source) noexcept
{
    if (this == &source)
        return *this;

    delete pos;

    pos = source.pos;
    symbol = source.symbol;

    source.pos = nullptr;
    source.symbol = 0;

    return *this; DID NOT END UP NEEDING!
}

*/
void objPos::setObjPos(objPos o)
{
    pos->x = o.pos->x;
    pos->y = o.pos->y;
    symbol = o.symbol;
}

void objPos::setObjPos(int xPos, int yPos, char sym)
{
    pos->x = xPos;
    pos->y = yPos;
    symbol = sym;
}

objPos objPos::getObjPos() const
{
    objPos returnPos;
    returnPos.pos->x = pos->x;
    returnPos.pos->y = pos->y;
    returnPos.symbol = symbol;
    
    return returnPos;
}

char objPos::getSymbol() const
{
    return symbol;
}

bool objPos::isPosEqual(const objPos* refPos) const
{
    return (refPos->pos->x == pos->x && refPos->pos->y == pos->y);
}

char objPos::getSymbolIfPosEqual(const objPos* refPos) const
{
    if(isPosEqual(refPos))
        return symbol;
    else
        return 0;
}
