#include "types.h"
#include "ee.h"
#include "dmas.h"
#include "vifpacket.h"
#include "blot.h"
#include "drawentry.h"

#define DITHER_PACKET_QUADWORDS 3
#define CLEAR_PACKET_QUADWORDS 0x25
#define BLOT_ORDER_SHIFT 18    // the depths a blot's draws have to themselves
#define VU1_DRAW_KIND 0x15

extern "C" {
void CopyQuadwords(s128 *destination, s128 *source, s32 count);
DRAWENTRY *AddDrawEntry(void); // appends an entry to the list
extern char g_gifsClearDepth[];             // the GIF packet that clears the depth buffer (BuildClearGifs)
extern char g_aqwDitherGifs[];             // the GIF packet that sets the dither
extern DMAS g_2dea28;
}

static inline void AddFlush(DMAS *dmas) { *dmas->piCur = VIF_CODE_FLUSH; dmas->piCur = dmas->piCur + 1; }
static inline void PadTo(DMAS *dmas, int remainder) {
    while (((sptr)dmas->piCur & 0xF) != remainder) { *dmas->piCur = 0; dmas->piCur = dmas->piCur + 1; }
}
static inline void AddQuadwords(DMAS *dmas, int code, void *source, int count) {
    *dmas->piCur = code;
    dmas->piCur += 1;
    CopyQuadwords((s128 *)dmas->piCur, (s128 *)source, count);
    dmas->piCur = dmas->piCur + count * 4;
}
static inline int *BeginPacket(DMAS *dmas, void *ditherPacket) {
    int *tag = dmas->piCur;
    *(s64 *)tag = DMA_TAG_CNT;
    dmas->piCur += 4;
    AddFlush(dmas);
    PadTo(dmas, 0xC);
    AddQuadwords(dmas, VIF_CODE_DIRECT | DITHER_PACKET_QUADWORDS, ditherPacket, DITHER_PACKET_QUADWORDS);
    return tag;
}
static inline void AddClear(DMAS *dmas, void *clearPacket) {
    int *cursor = dmas->piCur;
    while (((sptr)cursor & 0xF) != 0xC) {
        *cursor = 0;
        dmas->piCur += 1;
        cursor = dmas->piCur;
    }
    AddQuadwords(dmas, VIF_CODE_DIRECT | CLEAR_PACKET_QUADWORDS, clearPacket, CLEAR_PACKET_QUADWORDS);
}
static inline void AddFlushAndPad(DMAS *dmas) {
    AddFlush(dmas);
    PadTo(dmas, 0);
}
static inline void EndPacket(DMAS *dmas, int *tag) {
    *tag |= (((sptr)dmas->piCur - (sptr)tag) >> 4) - 1;
    *(s64 *)dmas->piCur = DMA_TAG_RET;
    dmas->piCur += 4;
}

// Adds the draw that comes before the blot's characters: the dither and the clear packets.
extern "C" void AddBlotSetupPacket(BLOT *blot)
{
    int *tag = BeginPacket(&g_2dea28, g_aqwDitherGifs);
    AddClear(&g_2dea28, g_gifsClearDepth);
    AddFlushAndPad(&g_2dea28);
    EndPacket(&g_2dea28, tag);
    DRAWENTRY *entry = AddDrawEntry();
    entry->kind = VU1_DRAW_KIND;
    entry->zSort = (float)(blot->order << BLOT_ORDER_SHIFT);
    entry->nExtra = 0;
    entry->pqwPacket = (u32 *)(EE_PHYSICAL((sptr)tag));
}
