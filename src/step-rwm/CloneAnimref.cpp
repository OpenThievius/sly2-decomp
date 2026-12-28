#include "sly2.h"
#include "guard.h"
#include "diranim.h"
extern "C" void *func_0020C010(u32 cb);
extern "C" void *func_0020CA00(u32 cb);
void CopyAb(void *, void *, unsigned int);

extern "C" void CloneAnimref(ANIMREF *ref)
{
    void *pcopy;
    switch (ref->kind) {
    case 2:
        pcopy = func_0020C010(sizeof(JUMPANIM));
        CopyAb(pcopy, ref->pdata, sizeof(JUMPANIM));
        ref->pdata = pcopy;
        break;
    case 3:
        pcopy = func_0020CA00(sizeof(DIRANIMS));
        CopyAb(pcopy, ref->pdata, sizeof(DIRANIMS));
        ref->pdata = pcopy;
        break;
    }
}
