#include "sw.h"
#include "types.h"
#include "gamesave.h"
extern SW g_sw;
extern "C" {

s32 NPercentCompleteSaveData(s32 *, SAVEDATA *);
int sprintf(char *, const char *, ...);

void GetPercentCompleteText(char *text) {
    sprintf(text, "%d%%", NPercentCompleteSaveData(((s32 *)&g_sw.savevars), &g_savedata));
}
}
