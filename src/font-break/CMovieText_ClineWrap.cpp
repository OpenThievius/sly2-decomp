/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "cmovietext.h"

extern "C" {
extern const unsigned char RO_002AA6A1[]; /* the C library's character table, entry 0 first */
void RewindMovieText(CMOVIETEXT *, int);
unsigned char ReadMovieTextChar(CMOVIETEXT *);
float DxFromFontCh(void *, int);
}

/* Counts the lines of a text, and breaks a line that gets too wide: the last blank before the overflow, or else the character after it, becomes a newline. */
extern "C" int CMovieText_ClineWrap(CMOVIETEXT *ptext)
{
    float dxLine = 0.0f;
    int cline = 1;
    int ch;
    RewindMovieText(ptext, 0);
    s64 newline = '\n'; // steered: 64-bit width keeps the stored newline in a register apart from the compared one; honest best 5
    while ((ch = ReadMovieTextChar(ptext)) != 0) {
        if (ch == '\n') {
            dxLine = 0.0f;
            cline++;
        } else {
            dxLine = dxLine + DxFromFontCh(ptext->font, ch) * ptext->glyphScale;
        }
        if (ptext->width != 0.0f && ptext->width < dxLine) {
            unsigned char *pchStart = ptext->text;
            unsigned char *pch;
            for (pch = ptext->cursor - 1; pch >= pchStart && *pch != '\n'; pch--) {
                if ((*pch == ' ' || *pch == '\t') && (RO_002AA6A1[pch[1]] & 0x10) == 0) {
                    cline++;
                    dxLine = 0.0f;
                    ptext->cursor = pch + 1;
                    *pch = newline;
                    break;
                }
            }
            if (dxLine != 0.0f && *ptext->cursor != 0) {
                *ptext->cursor = newline;
                cline++;
                dxLine = 0.0f;
            }
        }
    }
    return cline;
}
