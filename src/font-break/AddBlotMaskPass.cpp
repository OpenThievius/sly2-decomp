#include "blot.h"
#include "ee.h"
#include "vifpacket.h"
#include "drawentry.h"
extern "C" {
extern VIFS g_2dea28;
extern char VU1_START_0[], VU1_ENTRY_C0[], VU1_ENTRY_100[];
DRAWENTRY *AddDrawEntry(void);
/* calls the two VU1 programs, flushing before and after */
static inline void AddVifMscalPair(VIFS *pv, unsigned first, unsigned second)
{
    *(int *)pv->pbCur = VIF_CODE_FLUSHA;
    *(unsigned *)(pv->pbCur += 4) = first | VIF_CODE_MSCAL;
    *(unsigned *)(pv->pbCur += 4) = second | VIF_CODE_MSCAL;
    *(int *)(pv->pbCur += 4) = VIF_CODE_FLUSHA;
    pv->pbCur += 4;
}
void AddBlotMaskPass(BLOT *pblot, int kind, int unused, float base)
{
    u8 *tag = g_2dea28.pbCur;
    *(s64 *)tag = DMA_TAG_CNT;
    g_2dea28.pbCur += 0x10;
    switch (kind) {
    case 1:
        AddVifMscalPair(&g_2dea28, (unsigned)((uptr)VU1_START_0 >> 3), (unsigned)((uptr)VU1_ENTRY_C0 >> 3));
        break;
    case 2:
        AddVifMscalPair(&g_2dea28, (unsigned)((uptr)(VU1_START_0 + 0x30) >> 3), (unsigned)((uptr)VU1_ENTRY_C0 >> 3));
        break;
    case 3:
        AddVifMscalPair(&g_2dea28, (unsigned)((uptr)VU1_ENTRY_100 >> 3), (unsigned)((uptr)(VU1_START_0 + 0x60) >> 3));
        break;
    case 4:
        AddVifMscalPair(&g_2dea28, (unsigned)((uptr)VU1_ENTRY_100 >> 3), (unsigned)((uptr)(VU1_START_0 + 0x90) >> 3));
        break;
    }
    PadVif(&g_2dea28);
    *(int *)tag |= (int)((g_2dea28.pbCur - tag) >> 4) - 1;
    *(s64 *)g_2dea28.pbCur = DMA_TAG_RET;
    g_2dea28.pbCur += 0x10;
    DRAWENTRY *pentry = AddDrawEntry();
    pentry->kind = 0x15;
    float scaled = (float)(pblot->order << 0x12);
    pentry->pqwPacket = (u32 *)EE_PHYSICAL((sptr)tag);
    pentry->nExtra = 0;
    pentry->zSort = base + scaled;
}
}
