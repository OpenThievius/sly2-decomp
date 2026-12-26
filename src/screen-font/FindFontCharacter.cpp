#include "types.h"
extern "C" {
struct FONTCHARACTER {
    u8 unknown_0x0[0x20];
    s32 codeCount;
    s32 *codes; // sorted
};

// Finds a character in the font's codes: its place counted from 1, or 0 when the font has none.
s32 FindFontCharacter(FONTCHARACTER *font, u8 character) {
#ifdef VERSION_EU
    // the no-break space is drawn as a space
    if (character == 0xA0)
        character = ' ';
#endif
    s32 high = font->codeCount - 1;
    s32 low = 0;
    while (low <= high) {
        s32 middle = (high + low) / 2;
        s32 difference = character - font->codes[middle];
        if (difference == 0)
            return middle + 1;
        if (difference > 0)
            low = middle + 1;
        else
            high = middle - 1;
    }
    return 0;
}
}
