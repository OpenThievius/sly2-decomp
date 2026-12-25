#include "types.h"
#include "ee.h"
#include "dmas.h"

#define DMA_TAG_CNT 0x10000000
#define DMA_TAG_RET 0x60000000
#define VIF_FLUSH 0x11000000
#define VIF_DIRECT 0x50000000
#define DITHER_PACKET_QUADWORDS 3
#define CLEAR_PACKET_QUADWORDS 0x25
#define BLOT_ORDER_SHIFT 18    // the depths a blot's draws have to themselves
#define VU1_DRAW_KIND 0x15

// One draw of the frame's sorted list.
struct DRAWENTRY {
    int kind;
    float depth;
    int packet;
    int call;
};
struct BLOT {
    u8 unknown_0x0[0xA4];
    int order;
};

extern "C" {
void CopyAqw__FPvT0i(void *, void *, int);
DRAWENTRY *OnGameLoad__FP4GAME(void); // appends an entry to the list
extern char B_002DF010[];             // the GIF packet that clears the depth buffer (BuildClearGifs)
extern char B_00442210[];             // the GIF packet that sets the dither
extern DMAS g_2dea28;
}

static inline void AddFlush(DMAS *dmas) { *dmas->piCur = VIF_FLUSH; dmas->piCur = dmas->piCur + 1; }
static inline void PadTo(DMAS *dmas, int remainder) {
    while (((sptr)dmas->piCur & 0xF) != remainder) { *dmas->piCur = 0; dmas->piCur = dmas->piCur + 1; }
}
static inline void AddQuadwords(DMAS *dmas, int code, void *source, int count) {
    *dmas->piCur = code;
    dmas->piCur = dmas->piCur + 1;
    CopyAqw__FPvT0i(dmas->piCur, source, count);
    dmas->piCur = dmas->piCur + count * 4;
}
static inline int *BeginPacket(DMAS *dmas, void *ditherPacket) {
    int *tag = dmas->piCur;
    *(s64 *)tag = DMA_TAG_CNT;
    dmas->piCur = dmas->piCur + 4;
    AddFlush(dmas);
    PadTo(dmas, 0xC);
    AddQuadwords(dmas, VIF_DIRECT | DITHER_PACKET_QUADWORDS, ditherPacket, DITHER_PACKET_QUADWORDS);
    return tag;
}
static inline void AddClear(DMAS *dmas, void *clearPacket) {
    int *cursor = dmas->piCur;
    if (((sptr)cursor & 0xF) != 0xC) {
        do {
            *cursor = 0;
            dmas->piCur = dmas->piCur + 1;
            cursor = dmas->piCur;
        } while (((sptr)cursor & 0xF) != 0xC);
    }
    AddQuadwords(dmas, VIF_DIRECT | CLEAR_PACKET_QUADWORDS, clearPacket, CLEAR_PACKET_QUADWORDS);
}
static inline void AddFlushAndPad(DMAS *dmas) {
    AddFlush(dmas);
    PadTo(dmas, 0);
}
static inline void EndPacket(DMAS *dmas, int *tag) {
    *tag |= (((sptr)dmas->piCur - (sptr)tag) >> 4) - 1;
    *(s64 *)dmas->piCur = DMA_TAG_RET;
    dmas->piCur = dmas->piCur + 4;
}

// Adds the draw that comes before the blot's characters: the dither and the clear packets.
extern "C" void BuildBlotDmaHeader(BLOT *blot)
{
    int *tag = BeginPacket(&g_2dea28, B_00442210);
    AddClear(&g_2dea28, B_002DF010);
    AddFlushAndPad(&g_2dea28);
    EndPacket(&g_2dea28, tag);
    DRAWENTRY *entry = OnGameLoad__FP4GAME();
    entry->kind = VU1_DRAW_KIND;
    entry->depth = (float)(blot->order << BLOT_ORDER_SHIFT);
    entry->call = 0;
    entry->packet = EE_PHYSICAL((sptr)tag);
}
