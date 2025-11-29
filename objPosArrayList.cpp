#include "objPosArrayList.h"

objPosArrayList::objPosArrayList()
{
    sizeArray = 200; //Max  capacity
    sizeList = 0; //Empty for now
    aList = new objPos[sizeArray]; //Allocating storage
}

objPosArrayList::~objPosArrayList()
{
    delete[] aList; //Clean dynamic array
    aList = nullptr;
}


int objPosArrayList::getSize() const
{
    return sizeList;
}

//Insert at head, shift all elements right
void objPosArrayList::insertHead(objPos thisPos)
{
    if (sizeList >= sizeArray) return;

    for (int i = sizeList; i > 0; i--)
    {
        aList[i] = aList[i - 1];
    }

    aList[0] = thisPos;
    sizeList++;
}

// Insert at tail, no shift
void objPosArrayList::insertTail(objPos thisPos)
{
    if (sizeList >= sizeArray) return;

    aList[sizeList] = thisPos;
    sizeList++;
}

// Remove head, shift elements left
void objPosArrayList::removeHead()
{
    if (sizeList == 0) return;

    for (int i = 0; i < sizeList - 1; i++)
    {
        aList[i] = aList[i + 1];
    }

    sizeList--;
}

// Remove tail from end
void objPosArrayList::removeTail()
{
    if (sizeList == 0) return;

    sizeList--;
}

// Return head copy
objPos objPosArrayList::getHeadElement() const
{
    return aList[0];
}

// Return tail copy
objPos objPosArrayList::getTailElement() const
{
    return aList[sizeList - 1];
}

// Return N copy
objPos objPosArrayList::getElement(int index) const
{
    return aList[index];
}