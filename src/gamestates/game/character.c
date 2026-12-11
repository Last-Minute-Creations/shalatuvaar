#include "gamestates/game/character.h"
#include <ace/managers/memory.h>

tBitMap *s_pBitmap, *s_pMask;

tCharacter *characterCreate(void) {
	tCharacter *pChar = memAllocFast(sizeof(*pChar));
	pChar->sPos.wX = 4;
	pChar->sPos.wY = 2;
	s_pBitmap = bitmapCreateFromPath("data/knight.bm", 0);
	s_pMask = bitmapCreateFromPath("data/knight_mask.bm", 0);
	bobInit(&pChar->sBob, 16, 32, 1, bobCalcFrameAddress(s_pBitmap, 0), bobCalcFrameAddress(s_pMask, 0), 0, 0);
	return pChar;
}

void characterDestroy(tCharacter *pChar) {
	bitmapDestroy(s_pBitmap);
	bitmapDestroy(s_pMask);
	memFree(pChar, sizeof(*pChar));
}
