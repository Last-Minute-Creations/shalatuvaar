#ifndef GUARD_MELLE_GAMESTATES_GAME_MAP_H
#define GUARD_MELLE_GAMESTATES_GAME_MAP_H

#include <ace/types.h>
#include <ace/utils/bitmap.h>
#include "gamestates/game/character.h"

void mapCreate(void);
void mapDrawHex(tBitMap *pHex, UWORD uwX, UWORD uwY);
void mapDrawAxisHex(tBitMap *pHex, tAxisCoord *pAxis);
void mapPlaceCharacterOnHex(tCharacter *pChar);
void mapCheckAxisConstraints(tAxisCoord *pAxis);

#endif // GUARD_MELLE_GAMESTATES_GAME_MAP_H
