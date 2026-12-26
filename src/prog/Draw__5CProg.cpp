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
extern "C" {
void AllocStatic__4DMASiP2QW(GIFS *, int, QW *);
void AddDmaCnt__4DMAS(GIFS *);
void FillScreenRect__FP4RGBAP4GIFSffff(RGBA *, GIFS *, float, float, float, float);
float GTrunc__Ff(float);
void EndGifPacket(GIFS *);
void AddDmaEndTag(GIFS *);
void EndDmaCnt__4DMAS(GIFS *);
void DetachPacketBuffer(GIFS *, int *, QW **);
void SendPacketToBothBuffers(QW *);
void Draw__5CProg(CPROG *self) {
    QW aqw[0x400];
    GIFS gifs;
    AllocStatic__4DMASiP2QW(&gifs, 0x400, aqw);
    AddDmaCnt__4DMAS(&gifs);
    int fullWidth = (int)((float)self->total * 620.0f / (float)self->max);
    int width = (int)((float)fullWidth * ((float)(self->total - self->remaining) / (float)self->total));
    {
        RGBA back = self->rgbaDone;
        FillScreenRect__FP4RGBAP4GIFSffff(&back, &gifs, 10.0f, GTrunc__Ff(BAR_TOP_LINE) * UNITS_PER_FRAME_LINE, (float)(width + 10), GTrunc__Ff(BAR_TOP_LINE) * UNITS_PER_FRAME_LINE + 6.0f * UNITS_PER_FRAME_LINE);
    }
    RGBA fill;
    if (self->mode <= 0) fill = self->rgbaMode0;
    else if (self->mode == 1) fill = self->rgbaMode1;
    else fill = self->rgbaMode2;
    RGBA copy = fill;
    FillScreenRect__FP4RGBAP4GIFSffff(&copy, &gifs, (float)(width + 10), GTrunc__Ff(BAR_TOP_LINE) * UNITS_PER_FRAME_LINE, (float)(fullWidth + 10), GTrunc__Ff(BAR_TOP_LINE) * UNITS_PER_FRAME_LINE + 6.0f * UNITS_PER_FRAME_LINE);
    EndGifPacket(&gifs);
    AddDmaEndTag(&gifs);
    EndDmaCnt__4DMAS(&gifs);
    DetachPacketBuffer(&gifs, 0, 0);
    SendPacketToBothBuffers(aqw);
}
}
