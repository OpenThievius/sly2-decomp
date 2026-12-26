#include "sly2.h"

struct COLOR4 {
    char component[4];
};

struct CMOVIETEXT {
    u8 unknown_0x0[0x4];
    /* 0x04 */ unsigned char *cursor;
    /* 0x08 */ int font;
    /* 0x0C */ int baseFont;
    /* 0x10 */ int markupFont;
    /* 0x14 */ COLOR4 color;
    /* 0x18 */ COLOR4 baseColor;
    /* 0x1C */ COLOR4 markupColor;
    u8 unknown_0x20[0x40];
    /* 0x60 */ int fontChanged;
};

extern "C" void CMovieText_UpdateFont(CMOVIETEXT *);
#ifdef VERSION_EU
/* the font the code at the pointer asks for: 1 for '2', the markup font, -1 for any other */
extern "C" int CMovieText_CodeFont(CMOVIETEXT *, const unsigned char *);
#endif

// Applies the codes at the cursor and gives the character after them: & and any character switches to the markup font and
// color, &. back to the base ones, && is an ampersand.
unsigned char ReadMovieTextChar(CMOVIETEXT *text)
{
    int done = 0;
    text->fontChanged = 0;
    do {
        unsigned char *cursor = text->cursor;
        unsigned character = cursor[0];
        if (character == '&') {
            unsigned code = cursor[1];
            if (code == character) {
                done = 1;
                text->cursor = cursor + 1;
            } else {
                if (code == '.') {
                    text->cursor = cursor + 2;
                    text->font = text->baseFont;
                    text->color = text->baseColor;
                    text->fontChanged = 1;
                    CMovieText_UpdateFont(text);
                } else {
#ifdef VERSION_EU
                    int font = CMovieText_CodeFont(text, cursor + 1);
                    if (font == 1) {
                        text->font = text->markupFont;
                        text->cursor += 2;
                        text->color = text->markupColor;
                        text->fontChanged = 1;
                        CMovieText_UpdateFont(text);
                    } else {
                        done = 1;
                    }
#else
                    text->cursor = cursor + 2;
                    text->font = text->markupFont;
                    text->color = text->markupColor;
                    text->fontChanged = 1;
                    CMovieText_UpdateFont(text);
#endif
                }
            }
        } else {
            done = 1;
        }
    } while (done == 0);
    unsigned char *next = text->cursor;
    unsigned char result = *next;
    text->cursor = next + 1;
    return result;
}
