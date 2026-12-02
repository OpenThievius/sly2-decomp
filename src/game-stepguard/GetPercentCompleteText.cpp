#include "sw.h"
#include "types.h"
#include "gamesave.h"
extern SW B_003DD490;
extern "C" {

s32 NPercentCompleteSaveData(s32 *, SAVEDATA *);
int sprintf(char *, const char *, ...);

void GetPercentCompleteText(char *text) {
    sprintf(text, "%d%%", NPercentCompleteSaveData(((s32 *)&B_003DD490.savevars), &B_003D4A60));
}
}
