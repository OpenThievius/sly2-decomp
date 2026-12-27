#include "types.h"
#include "rgba.h"

static inline float Min(float a, float b) { return b < a ? b : a; }
static inline float Max(float a, float b) { return b > a ? b : a; }

extern "C" void CombineColorTransforms(RGBA *prgbaParentMul, RGBA *prgbaParentAdd, RGBA *prgbaSlotMul,
                                       RGBA *prgbaSlotAdd, RGBA *prgbaOutMul, RGBA *prgbaOutAdd)
{
    u8 *parentMul = (u8 *)prgbaParentMul;
    u8 *parentAdd = (u8 *)prgbaParentAdd;
    u8 *slotMul = (u8 *)prgbaSlotMul;
    u8 *slotAdd = (u8 *)prgbaSlotAdd;
    u8 *outMul = (u8 *)prgbaOutMul;
    u8 *outAdd = (u8 *)prgbaOutAdd;
    for (int i = 0; i < 4; i++) {
        float pm = (float)((int)parentMul[i] - 0x7F) * (1.0f / 127.0f);
        float sm = (float)((int)slotMul[i] - 0x7F) * (1.0f / 127.0f);
        pm = Max(Min(pm, 1.0f), -1.0f);
        sm = Max(Min(sm, 1.0f), -1.0f);
        float mul = Min(pm * sm, 1.0f);
        float pa = (float)parentAdd[i] - 127.0f;
        float add = pm * ((float)slotAdd[i] - 127.0f) + pa;
        add = Min(add, 128.0f);
        outMul[i] = (unsigned char)(int)(Max(mul, -1.0f) * 127.0f + 128.0f);
        outAdd[i] = (unsigned char)(int)(Max(add, -127.0f) + 127.0f);
    }
}
