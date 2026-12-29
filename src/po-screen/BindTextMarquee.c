#include "types.h"
struct SW;

char *PchzStringFromId(struct SW *psw, int id);
char *strcpy(char *, const char *);
extern s32 B_003DA0D8;
extern s32 g_sw;

void BindTextMarquee(char *arg0) {
    strcpy(arg0, PchzStringFromId(&g_sw, B_003DA0D8));
}
