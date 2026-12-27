#include "fbfont.h"
extern "C" {
s32 FindFontCharacter(MOVIEFONT *font, u8 character);

f32 DxFromFontCh(MOVIEFONT *font, s32 ch) {
    f32 dx;

    s32 iglyph = FindFontCharacter(font, ch & 0xFF);
    if (iglyph != 0) {
        dx = font->adx[iglyph - 1];
    } else {
        dx = 0.0f;
    }
    return dx;
}

}
