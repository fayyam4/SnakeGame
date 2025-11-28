#ifndef PLAYER_H
#define PLAYER_H

#include "GameMechs.h"
#include "objPos.h"
#include "objPosArrayList.h"

class Player
{
    // Construct the remaining declaration from the project manual.

    // Only some sample members are included here

    // You will include more data members and member functions to complete your design.

    
    public:

        enum Dir { STOP, UP, DOWN, LEFT, RIGHT };

        Player(GameMechs* thisGMRef);
        ~Player();

        void updatePlayerDir();
        void movePlayer();

        objPosArrayList* getPlayerPos() const;

        // More methods to be added here

    private:
        GameMechs* mainGameMechsRef;
        objPosArrayList* playerPosList;         

        Dir myDir;
};

#endif