#include "blot.h"
#include "ee.h"
#include "vifs.h"
struct SLOT { int a; float f; int c; int d; };
extern "C" {
extern VIFS g_2dea28;
extern char VU1_START_0[], VU1_ENTRY_C0[], VU1_ENTRY_100[];
SLOT *OnGameLoad__FP4GAME(void);
static inline void Pad(VIFS *pv) { while ((sptr)pv->pbCur & 0xF) { *(int *)pv->pbCur = 0; pv->pbCur = pv->pbCur + 4; } }
static inline void Emit(VIFS *pv, unsigned first, unsigned second)
{
    *(int *)pv->pbCur = 0x13000000;
    *(unsigned *)(pv->pbCur += 4) = first | 0x14000000;
    *(unsigned *)(pv->pbCur += 4) = second | 0x14000000;
    *(int *)(pv->pbCur += 4) = 0x13000000;
    pv->pbCur += 4;
}
void func_00217298(BLOT *self, int kind, int unused, float base)
{
    u8 *tag = g_2dea28.pbCur;
    *(s64 *)tag = 0x10000000;
    g_2dea28.pbCur = g_2dea28.pbCur + 0x10;
    switch (kind) {
    case 1:
        *(int *)g_2dea28.pbCur = 0x13000000;
        *(unsigned *)(g_2dea28.pbCur += 4) = (unsigned)((uptr)VU1_START_0 >> 3) | 0x14000000;
        *(unsigned *)(g_2dea28.pbCur += 4) = (unsigned)((uptr)(VU1_ENTRY_C0) >> 3) | 0x14000000;
        *(int *)(g_2dea28.pbCur += 4) = 0x13000000;
        g_2dea28.pbCur += 4;
        break;
    case 2:
        *(int *)g_2dea28.pbCur = 0x13000000;
        *(unsigned *)(g_2dea28.pbCur += 4) = (unsigned)((uptr)(VU1_START_0 + 0x30) >> 3) | 0x14000000;
        *(unsigned *)(g_2dea28.pbCur += 4) = (unsigned)((uptr)(VU1_ENTRY_C0) >> 3) | 0x14000000;
        *(int *)(g_2dea28.pbCur += 4) = 0x13000000;
        g_2dea28.pbCur += 4;
        break;
    case 3:
        *(int *)g_2dea28.pbCur = 0x13000000;
        *(unsigned *)(g_2dea28.pbCur += 4) = (unsigned)((uptr)(VU1_ENTRY_100) >> 3) | 0x14000000;
        *(unsigned *)(g_2dea28.pbCur += 4) = (unsigned)((uptr)(VU1_START_0 + 0x60) >> 3) | 0x14000000;
        *(int *)(g_2dea28.pbCur += 4) = 0x13000000;
        g_2dea28.pbCur += 4;
        break;
    case 4:
        *(int *)g_2dea28.pbCur = 0x13000000;
        *(unsigned *)(g_2dea28.pbCur += 4) = (unsigned)((uptr)(VU1_ENTRY_100) >> 3) | 0x14000000;
        *(unsigned *)(g_2dea28.pbCur += 4) = (unsigned)((uptr)(VU1_START_0 + 0x90) >> 3) | 0x14000000;
        *(int *)(g_2dea28.pbCur += 4) = 0x13000000;
        g_2dea28.pbCur += 4;
        break;
    }
    Pad(&g_2dea28);
    *(int *)tag |= (int)((g_2dea28.pbCur - tag) >> 4) - 1;
    *(s64 *)g_2dea28.pbCur = 0x60000000;
    g_2dea28.pbCur += 0x10;
    SLOT *slot = OnGameLoad__FP4GAME();
    slot->a = 0x15;
    float scaled = (float)(self->order << 0x12);
    slot->c = EE_PHYSICAL((sptr)tag);
    slot->d = 0;
    slot->f = base + scaled;
}
}
