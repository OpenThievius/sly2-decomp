#include "types.h"

s32 IEpisodeCurrent(void);
char *PchzStringFromId(s32 *, s32);
s32 SidEpisodeName(s32);
char *strcpy(char *, const char *);
extern s32 g_sw;

void GetEpisodeNameText(char *text) {
    strcpy(text, PchzStringFromId(&g_sw, SidEpisodeName(IEpisodeCurrent())));
}
