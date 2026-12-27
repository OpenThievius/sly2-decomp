#include "sly2.h"
#include "rgba.h"
#include "cprog.h"
#include "gifs.h"
#include "screen.h"
/* layout units per line of the full frame */
#define UNITS_PER_FRAME_LINE (0.5f / GS_LINES_PER_UNIT)
/* the bar's top, in lines of the full frame */
#ifdef VERSION_EU
#define BAR_TOP_LINE 471.03705f
#else
#define BAR_TOP_LINE 412.90909f
#endif
/* the bar's left edge, the width that stands for CPROG::max and the bar's height in lines of the full frame */
#define BAR_LEFT 10
#define BAR_WIDTH 620.0f
#define BAR_HEIGHT_LINES 6.0f
#define PACKET_QUADWORDS 0x400
extern "C" {
struct DMAS;
void AllocStatic__4DMASiP2QW(DMAS *dmas, s32 quadwordCount, QW *memory);
struct DMAS;
void AddDmaCnt__4DMAS(DMAS *dmas);
void FillScreenRect__FP4RGBAP4GIFSffff(RGBA *, GIFS *, float, float, float, float);
float GTrunc__Ff(float);
void EndGifPacket(GIFS *);
struct DMAS;
void AddDmaEndTag(DMAS *dmas);
struct DMAS;
void EndDmaCnt__4DMAS(DMAS *dmas);
struct DMAS;
void DetachPacketBuffer(DMAS *dmas, u32 *quadwordCount, QW **quadwords);
void SendPacketToBothBuffers(QW *);
void Draw__5CProg(CPROG *prog) {
    QW aqw[PACKET_QUADWORDS];
    GIFS gifs;
    AllocStatic__4DMASiP2QW(&gifs, PACKET_QUADWORDS, aqw);
    AddDmaCnt__4DMAS(&gifs);
    int fullWidth = (int)((float)prog->total * BAR_WIDTH / (float)prog->max);
    int width = (int)((float)fullWidth * ((float)(prog->total - prog->remaining) / (float)prog->total));
    {
        RGBA back = prog->rgbaDone;
        FillScreenRect__FP4RGBAP4GIFSffff(&back, &gifs, (float)BAR_LEFT, GTrunc__Ff(BAR_TOP_LINE) * UNITS_PER_FRAME_LINE, (float)(width + BAR_LEFT), GTrunc__Ff(BAR_TOP_LINE) * UNITS_PER_FRAME_LINE + BAR_HEIGHT_LINES * UNITS_PER_FRAME_LINE);
    }
    RGBA fill;
    if (prog->mode <= 0) fill = prog->rgbaMode0;
    else if (prog->mode == 1) fill = prog->rgbaMode1;
    else fill = prog->rgbaMode2;
    RGBA copy = fill;
    FillScreenRect__FP4RGBAP4GIFSffff(&copy, &gifs, (float)(width + BAR_LEFT), GTrunc__Ff(BAR_TOP_LINE) * UNITS_PER_FRAME_LINE, (float)(fullWidth + BAR_LEFT), GTrunc__Ff(BAR_TOP_LINE) * UNITS_PER_FRAME_LINE + BAR_HEIGHT_LINES * UNITS_PER_FRAME_LINE);
    EndGifPacket(&gifs);
    AddDmaEndTag(&gifs);
    EndDmaCnt__4DMAS(&gifs);
    DetachPacketBuffer(&gifs, 0, 0);
    SendPacketToBothBuffers(aqw);
}
}
