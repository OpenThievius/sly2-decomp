#include "sw.h"
#include "types.h"
#include "gamesave.h"
extern SW g_sw;
extern "C" {

int NPercentCompleteSaveData(SAVEVARS *psavevars, unsigned char *pb);
int sprintf(char *, const char *, ...);

void GetPercentCompleteText(char *text) {
    sprintf(text, "%d%%", NPercentCompleteSaveData(&g_sw.savevars, (unsigned char *)&g_savedata));
}
}
