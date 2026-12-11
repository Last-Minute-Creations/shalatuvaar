#pragma once

#include <ace/managers/viewport/simplebuffer.h>
#include <ace/managers/state.h>

#define GAME_BPP 5

extern tBitMap *g_pHexGrn;
extern tBitMap *g_pHexMask;
extern tSimpleBufferManager *g_pGameBuffer;
extern tBitMap *g_pGamePristine;
extern tState g_sGsGame;
