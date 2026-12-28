#include "sw.h"
#include "sly2.h"
#include "rgba.h"
extern SW B_003DD490;
struct RGBA5551 { unsigned short r : 5, g : 5, b : 5, a : 1; };
extern "C" void FilterColorRgba8_1ed278(RGBA *);

static inline void SetRgba(RGBA *prgba, unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    prgba->r = r;
    prgba->g = g;
    prgba->b = b;
    prgba->a = a;
}

/* FilterColorRgba8 for a 16-bit colour, which it widens to 8 bits a channel and narrows again */
extern "C" void FilterColorRgba5551_1ed1a8(RGBA5551 *pcolor)
{
    RGBA rgba;
    RGBA filtered;
    RGBA5551 color;
    if (B_003DD490.field_0x3E38) {
        SetRgba(&rgba, pcolor->r << 3, pcolor->g << 3, pcolor->b << 3, pcolor->a ? 0xFF : 0);
        FilterColorRgba8_1ed278(&rgba);
        filtered = rgba;
        color.r = filtered.r >> 3;
        color.g = filtered.g >> 3;
        color.b = filtered.b >> 3;
        color.a = filtered.a >> 7;
        *pcolor = color;
    }
}
