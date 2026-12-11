#include "gamestates/game/map.h"
#include <ace/managers/blit.h>
#include <ace/utils/disk_file.h>
#include "gamestates/game/game.h"
#include "gamestates/game/hex.h"

UBYTE s_pMapData[HEX_COUNT_X][HEX_COUNT_Y];

static void mapDrawAll(void) {
	for(UBYTE ubY = 0; ubY < HEX_COUNT_Y; ++ubY) {
		for(UBYTE ubX = 0; ubX < HEX_COUNT_X; ++ubX) {
			// if(s_pMapData[ubX][ubY] == '#') {
				mapDrawHex(g_pHexGrn, ubX, ubY);
			// }
			// TODO: else - print inactive?
		}
	}
}

void mapCreate(void) {
	logBlockBegin("mapCreate()");
	tFile *pMapFile = diskFileOpen("data/map.txt", DISK_FILE_MODE_READ, 1);
	UBYTE ubTile;
	UBYTE ubX = 0, ubY = 0;
	while(!fileIsEof(pMapFile)) {
		fileReadBytes(pMapFile, &ubTile, sizeof(UBYTE));
		if(ubTile == '\n') {
			ubX = 0;
			++ubY;
			continue;
		}

		if(ubTile == '\r') {
			continue;
		}

		if(ubX >= HEX_COUNT_X) {
			logWrite("ERR: map X out of bounds");
			continue;
		}
		if(ubY >= HEX_COUNT_Y) {
			logWrite("ERR: map Y out of bounds");
			continue;
		}

		s_pMapData[ubX][ubY] = ubTile;
		++ubX;
	}

	fileClose(pMapFile);
	logBlockEnd("mapCreate()");
	mapDrawAll();
}

void mapDrawHex(tBitMap *pHex, UWORD uwX, UWORD uwY) {
	UWORD uwBmX, uwBmY;

	uwBmX = uwX*HEX_ADD_X;
	uwBmY = uwY*HEX_ADD_Y;
	if(uwY & 1)
		uwBmX += HEX_ADD_X >> 1;
	blitCopyMask(
		pHex, 0, 0,
		g_pGameBuffer->pBack, uwBmX, uwBmY,
		HEX_HEIGHT, HEX_HEIGHT,
		g_pHexMask->Planes[0]
	);
	blitCopy( // TODO: optimize with D=A aligned blit
		g_pGameBuffer->pBack, uwBmX, uwBmY,
		g_pGamePristine, uwBmX, uwBmY,
		HEX_HEIGHT, HEX_HEIGHT, MINTERM_COOKIE
	);
}

void mapDrawAxisHex(tBitMap *pHex, tAxisCoord *pAxis) {
	tRectCoord sRect;
	hexAxisToRect(pAxis, &sRect);
	mapDrawHex(pHex, sRect.wC, sRect.wR);
}

void mapPlaceCharacterOnHex(tCharacter *pChar) {
	UWORD uwDstX, uwDstY;
	tRectCoord sRect;

	hexAxisToRect(&pChar->sPos, &sRect);

	uwDstX = (sRect.wC * HEX_WIDTH) + (HEX_WIDTH / 2) - (pChar->sBob.uwWidth / 2);
	if(sRect.wR & 1) {
		uwDstX += HEX_WIDTH >> 1;
	}
	uwDstY = (sRect.wR) * 50 + (HEX_HEIGHT / 2) - (pChar->sBob.uwHeight / 2);
	pChar->sBob.sPos.uwX = uwDstX;
	pChar->sBob.sPos.uwY = uwDstY;
}

void mapCheckAxisConstraints(tAxisCoord *pAxis) {
	tRectCoord sRect;

	hexAxisToRect(pAxis, &sRect);
	if(sRect.wC < 0)
		sRect.wC = 0;
	if(sRect.wC >= HEX_COUNT_X)
		sRect.wC = HEX_COUNT_X-1;
	if(sRect.wR < 0)
		sRect.wR = 0;
	if(sRect.wR >= HEX_COUNT_Y)
		sRect.wR = HEX_COUNT_Y-1;
	hexRectToAxis(&sRect, pAxis);
}
