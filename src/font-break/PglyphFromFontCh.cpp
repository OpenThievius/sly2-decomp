#include "fbfont.h"
extern "C" {
s32 FindFontCharacter(MOVIEFONT *, s32);

MOVIEGLYPH *PglyphFromFontCh(MOVIEFONT *font, s32 ch) {
    MOVIEGLYPH *pglyph;

    s32 iglyph = FindFontCharacter(font, ch & 0xFF);
    if (iglyph != 0) {
        pglyph = font->aglyph + iglyph;
    } else {
        pglyph = 0;
    }
    return pglyph;
}

}
