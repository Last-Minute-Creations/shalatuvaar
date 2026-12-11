#include "gamestates/game/game.h"
#include <ace/generic/screen.h>
#include <ace/utils/bitmap.h>
#include <ace/utils/extview.h>
#include <ace/utils/palette.h>
#include <ace/managers/viewport/simplebuffer.h>
#include <ace/managers/key.h>
#include <ace/managers/mouse.h>
#include <ace/managers/game.h>
#include <ace/managers/blit.h>
#include <ace/managers/bob.h>
#include <ace/managers/system.h>
#include "gamestates/game/map.h"
#include "gamestates/game/character.h"

tSimpleBufferManager *g_pGameBuffer;
tBitMap *g_pGamePristine;
tBitMap *g_pHexMask;
tBitMap *g_pHexGrn;

static tView *s_pGameView;
static tVPort *s_pGameVPort;
static tCameraManager *s_pCamera;
static tCharacter *s_pMainChar;

static tBitMap *s_pCursorFrame;
static tBitMap *s_pCursorMask;
static tBob s_sBobCursor;

static tAxisCoord s_sMouseAxisCoord, s_sMousePrevAxisCoord;

static tBitMap *s_pHexSel;

#define GAME_BUFFER_WIDTH (HEX_COUNT_X * HEX_HEIGHT)
#define GAME_BUFFER_HEIGHT (HEX_HEIGHT + (HEX_COUNT_Y - 1) * 50)

static void gsGameCreate(void) {
	s_sMouseAxisCoord.wX = 0;
	s_sMouseAxisCoord.wY = 0;
	s_sMousePrevAxisCoord.wX = 0;
	s_sMousePrevAxisCoord.wY = 0;

	s_pGameView = viewCreate(0,
		TAG_VIEW_COPLIST_MODE, VIEW_COPLIST_MODE_BLOCK,
	TAG_DONE);

	s_pGameVPort = vPortCreate(0,
		TAG_VPORT_VIEW, s_pGameView,
		TAG_VPORT_BPP, GAME_BPP,
	TAG_DONE);

	g_pGameBuffer = simpleBufferCreate(0,
		TAG_SIMPLEBUFFER_VPORT, s_pGameVPort,
		TAG_SIMPLEBUFFER_BOUND_WIDTH, GAME_BUFFER_WIDTH,
		TAG_SIMPLEBUFFER_BOUND_HEIGHT, GAME_BUFFER_HEIGHT,
		TAG_SIMPLEBUFFER_BITMAP_FLAGS, BMF_CLEAR | BMF_INTERLEAVED,
	TAG_DONE);

	g_pGamePristine = bitmapCreate(
		bitmapGetByteWidth(g_pGameBuffer->pBack) * 8, g_pGameBuffer->pBack->Rows, GAME_BPP, BMF_INTERLEAVED
	);

	paletteLoadFromPath("data/amidb32.plt", s_pGameVPort->pPalette, 32);
	s_pCamera = g_pGameBuffer->pCamera;

	g_pHexMask = bitmapCreateFromPath("data/hex_mask.bm", 0);
	s_pHexSel = bitmapCreateFromPath("data/hex_sel.bm", 0);
	g_pHexGrn = bitmapCreateFromPath("data/hex_grn.bm", 0);

	mapCreate();
	for(UWORD uwX = 0; uwX < GAME_BUFFER_WIDTH; uwX += GAME_BUFFER_WIDTH / 2) {
		for(UWORD uwY = 0; uwY < GAME_BUFFER_HEIGHT; uwY += GAME_BUFFER_HEIGHT / 4) {
			blitCopyAligned(
				g_pGameBuffer->pBack, uwX, uwY, g_pGamePristine, uwX, uwY,
				GAME_BUFFER_WIDTH / 2, GAME_BUFFER_HEIGHT / 4
			);
		}
	}
	bobManagerCreate(g_pGameBuffer->pFront, g_pGameBuffer->pBack, g_pGamePristine, g_pGameBuffer->uBfrBounds.uwY);
	s_pCursorFrame = bitmapCreateFromPath("data/cursor.bm", 0);
	s_pCursorMask = bitmapCreateFromPath("data/cursor_mask.bm", 0);
	bobInit(
		&s_sBobCursor, 16, 16, 1,
		bobCalcFrameAddress(s_pCursorFrame, 0),
		bobCalcFrameAddress(s_pCursorMask, 0),
		0, 0
	);

	s_pMainChar = characterCreate();
	bobReallocateBuffers();

	mapPlaceCharacterOnHex(s_pMainChar);
	viewLoad(s_pGameView);
	systemUnuse();
}

static void gsGameLoop(void) {
	static UBYTE ubCursorOnNewTile = 2;

	if(keyUse(KEY_ESCAPE)) {
		gameExit();
		return;
	}

	bobBegin(g_pGameBuffer->pBack);

	// Do a scroll if mouse is on edge of screen
	if(mouseGetX(MOUSE_PORT_1) >= 320 - 6) {
		cameraMoveBy(s_pCamera, 2, 0);
	}
	if(mouseGetX(MOUSE_PORT_1) <= 0 + 6) {
		cameraMoveBy(s_pCamera, -2, 0);
	}
	if(mouseGetY(MOUSE_PORT_1) <= 0 + 6) {
		cameraMoveBy(s_pCamera, 0, -2);
	}
	if(mouseGetY(MOUSE_PORT_1) >= 256 - 6) {
		cameraMoveBy(s_pCamera, 0, 2);
	}

	// Detect hex under cursor
	UWORD uwMouseMapX, uwMouseMapY;
	uwMouseMapX = mouseGetX(MOUSE_PORT_1) + s_pCamera->uPos.uwX;
	uwMouseMapY = mouseGetY(MOUSE_PORT_1) + s_pCamera->uPos.uwY;
	hexGetAxisFromPixel(uwMouseMapX, uwMouseMapY, &s_sMouseAxisCoord);

	// Check tile cursor position with map constraints
	mapCheckAxisConstraints(&s_sMouseAxisCoord);

	if(
		s_sMouseAxisCoord.wX != s_sMousePrevAxisCoord.wX ||
		s_sMouseAxisCoord.wY != s_sMousePrevAxisCoord.wY
	)
		++ubCursorOnNewTile;

	if(ubCursorOnNewTile) {
		if(ubCursorOnNewTile == 1) {
			// Undraw selection
			mapDrawAxisHex(g_pHexGrn, &s_sMousePrevAxisCoord);
		}
		// Draw selection on new tile
		mapDrawAxisHex(s_pHexSel, &s_sMouseAxisCoord);
		// TODO: Draw all objects on old & new tile.
		// remove undraw if drawing only needed below.
		mapPlaceCharacterOnHex(s_pMainChar);
		ubCursorOnNewTile = 0;
	}

	// DEBUG
	// if(mouseUse(MOUSE_LMB)) {
		// logWrite(
			// "Mouse pos on bitmap: %u, %u, axis: %d, %d, rect: %d, %d\n",
			// uwMouseMapX, uwMouseMapY,
			// sMouseAxisCoord.wX, sMouseAxisCoord.wY,
			// sMouseRectCoord.wC, sMouseRectCoord.wR
		// );
	// }
	if(mouseUse(MOUSE_PORT_1, MOUSE_LMB)) {
		s_pMainChar->sPos.wX = s_sMouseAxisCoord.wX;
		s_pMainChar->sPos.wY = s_sMouseAxisCoord.wY;
		mapPlaceCharacterOnHex(s_pMainChar);
	}
	bobPush(&s_pMainChar->sBob);

	s_sBobCursor.sPos.uwX = uwMouseMapX;
	s_sBobCursor.sPos.uwY = uwMouseMapY;
	bobPush(&s_sBobCursor);
	bobEnd();

	viewProcessManagers(s_pGameView);
	copProcessBlocks();
	vPortWaitForEnd(s_pGameVPort);

	// Update "previous" mouse coord on map
	s_sMousePrevAxisCoord.wX = s_sMouseAxisCoord.wX;
	s_sMousePrevAxisCoord.wY = s_sMouseAxisCoord.wY;
}

static void gsGameDestroy(void) {
	systemUse();
	viewLoad(0);

	characterDestroy(s_pMainChar);
	bitmapDestroy(g_pHexMask);
	bitmapDestroy(s_pHexSel);
	bitmapDestroy(g_pHexGrn);
	bitmapDestroy(s_pCursorFrame);
	bitmapDestroy(s_pCursorMask);
	bitmapDestroy(g_pGamePristine);

	viewDestroy(s_pGameView);
}

tState g_sGsGame = {.cbCreate = gsGameCreate, .cbLoop = gsGameLoop, .cbDestroy = gsGameDestroy};
