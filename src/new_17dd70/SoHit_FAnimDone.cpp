#include "sohit.h"
extern "C" {
struct ASEGA;
s32 FAsegaGone(ASEGA *asega);
s32 GetSmaCur(s32);
s32 GetSmaGoal(s32);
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
