#include "gamestates/game/character.h"
#include <ace/managers/memory.h>

tBitMap *s_pBitmap, *s_pMask;

tCharacter *characterCreate(void) {
	tCharacter *pChar;

	pChar = memAllocFast(sizeof(tCharacter));
	pChar->sPos.wX = 4;
	pChar->sPos.wY = 2;
	s_pBitmap = bitmapCreateFromFile("data/knight.bm");
	s_pMask = bitmapCreateFromFile("data/knight_mask.bm");
	bobNewInit(&pChar->sBob, 32, s_pBitmap->Rows, 1, s_pBitmap, s_pMask, 0, 0);
	return pChar;
}

void characterDestroy(tCharacter *pChar) {
	bitmapDestroy(s_pBitmap);
	bitmapDestroy(s_pMask);
	memFree(pChar, sizeof(tCharacter));
}
