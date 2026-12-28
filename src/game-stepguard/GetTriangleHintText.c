#include "types.h"


char *PchzStringFromId(s32 *, s32);
char *strcat(char *, const char *);
char *strcpy(char *, const char *);
extern s32 g_sw;

void GetTriangleHintText(char *text) {
    strcpy(text, PchzStringFromId(&g_sw, 0x40));
    strcat(text, " : &2T&.");
}
