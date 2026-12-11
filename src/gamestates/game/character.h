#pragma once

#include <ace/types.h>
#include <ace/managers/bob.h>
#include "gamestates/game/hex.h"

typedef struct _tCharacter {
	tAxisCoord sPos;
	tBob sBob;
} tCharacter;

tCharacter *characterCreate(void);

void characterDestroy(tCharacter *pCharacter);
