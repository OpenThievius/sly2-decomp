#include "sohit.h"
extern "C" {
s32 FAsegaGone(s32);
s32 GetSmaCur(s32);
s32 GetSmaGoal(s32);
s32 func_0017F550(SOHIT *psohit) {
    if (psohit->hAsega != 0) {
        return FAsegaGone(psohit->hAsega);
    }
    s32 result = 1;
    if (psohit->hSma != 0) {
        result = GetSmaCur(psohit->hSma) == GetSmaGoal(psohit->hSma);
    }
    return result;
}
}
