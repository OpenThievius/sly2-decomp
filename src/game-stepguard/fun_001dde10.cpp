#include "jobmenu.h"

extern "C" {
char *PchzStringFromId(void *, s32);
char *strcpy(char *, const char *);
extern JOBMENU B_003DA3C0;
extern char B_003DD490[];

void func_001DDE10(char *text) {
    if (B_003DA3C0.pjobSel != 0) {
        strcpy(text, PchzStringFromId(B_003DD490, B_003DA3C0.pjobSel->field_0x70));
    }
}
}
