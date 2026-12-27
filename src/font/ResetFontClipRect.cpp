#include "cfont.h"
#include "screen.h"

#define GIF_REG_AD 0xE // the GIF tag's descriptor of a register write
#define GS_SCISSOR_1 0x40
#define GS_SCISSOR(x0, x1, y0, y1) ((u64)(x0) | (u64)(x1) << 16 | (u64)(y0) << 32 | (u64)(y1) << 48)

extern "C" {
void AddPrimPack__4GIFSiiUl(GIFS *gifs, int prim, int registerCount, u64 registers);
void PackAD__4GIFSll(GIFS *gifs, s64 reg, s64 value);

// Puts the scissor BeginFontDraw set for a text box back to the whole screen.
void ResetFontClipRect(CFONT *font, CTextBox *textBox, GIFS *gifs) {
    if (textBox != 0) {
        AddPrimPack__4GIFSiiUl(gifs, 0, 1, GIF_REG_AD);
        PackAD__4GIFSll(gifs, GS_SCISSOR_1, GS_SCISSOR(0, 511, 0, GS_FIELD_HEIGHT - 1));
    }
}
}
