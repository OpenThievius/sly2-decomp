#include "sohit.h"
struct SMA;
extern "C" {
struct ASEGA;
s32 FAsegaGone(ASEGA *asega);
int GetSmaCur(SMA *psma);
int GetSmaGoal(SMA *psma);
s32 SoHit_FAnimDone(SOHIT *psohit) {
    if (psohit->hAsega != 0) {
        return FAsegaGone((ASEGA *)psohit->hAsega);
    }
    s32 result = 1;
    if (psohit->hSma != 0) {
        result = GetSmaCur(psohit->hSma) == GetSmaGoal(psohit->hSma);
    }
    return result;
}
}
