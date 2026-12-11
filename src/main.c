#include "main.h"

#include <ace/generic/main.h>
#include <ace/managers/state.h>
#include <ace/managers/key.h>
#include <ace/managers/mouse.h>

#include "gamestates/game/game.h"

tStateManager *s_pGsManager;

void genericCreate(void) {
	mouseCreate(MOUSE_PORT_1);
	keyCreate();

	s_pGsManager = stateManagerCreate();
	statePush(s_pGsManager, &g_sGsGame);
}

void genericProcess(void) {
	mouseProcess();
	keyProcess();
	stateProcess(s_pGsManager);
}

void genericDestroy(void) {
	stateManagerDestroy(s_pGsManager);
	keyDestroy();
	mouseDestroy();
}
