// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jsg.h"
#include "jsge.h"
extern JSGE B_003DA740; /* handed out when the list is full */
extern "C" JSGE *PjsgeAllocJsg(JSG *pjsg, int jsgek, int fAsync)
{
    int cjsge = pjsg->cjsge;
    int cjsgeMax = pjsg->cjsgeMax;
    if (cjsgeMax < 0)
        cjsgeMax = 0x200;
    if (cjsge >= cjsgeMax)
        return &B_003DA740;
    pjsg->cjsge = cjsge + 1;
    JSGE *pjsge = &((JSGE *)pjsg->ajsge)[cjsge];
    memset(pjsge, 0, sizeof(JSGE));
    pjsge->jsgek = jsgek;
    pjsge->fAsync = fAsync;
    return pjsge;
}
