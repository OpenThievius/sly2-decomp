#include "cfont.h"

extern struct CFONT *g_apfont[]; // the registered fonts, by their number

void RegisterFont(struct CFONT *font) {
    g_apfont[font->fontk] = font;
}
