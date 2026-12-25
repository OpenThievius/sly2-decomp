#include "cfont.h"

extern struct CFONT *B_002DE9F0[]; // the registered fonts, by their number

void RegisterFont(struct CFONT *font) {
    B_002DE9F0[font->fontk] = font;
}
