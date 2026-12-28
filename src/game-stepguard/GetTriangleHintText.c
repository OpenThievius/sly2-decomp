#include "types.h"


struct SW;
char *PchzStringFromId(struct SW *psw, int id);
char *strcat(char *, const char *);
char *strcpy(char *, const char *);
extern s32 g_sw;

void GetTriangleHintText(char *text) {
    strcpy(text, PchzStringFromId((struct SW *)&g_sw, 0x40));
    strcat(text, " : &2T&.");
}
