/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "subtitle.h"

struct SW;
extern struct SW g_sw;

char *PchzStringFromId(struct SW *psw, s32 id);
char *strcpy(char *, const char *);

void CopySubtitleText(struct SUBTITLE *psubtitle, char *pchDestination) {
    s32 sid;

    sid = psubtitle->sid;
    if (sid == -1) {
        *pchDestination = 0;
        return;
    }
    strcpy(pchDestination, PchzStringFromId(&g_sw, sid));
}
