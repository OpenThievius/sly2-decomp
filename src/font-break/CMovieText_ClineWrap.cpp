/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"

struct CMOVIETEXT {
    unsigned char *pchzStart;
    unsigned char *pchCur;
    void *pfont;
    u8 unknown_0xC[0x68];
    float dx; /* the width to wrap at, 0 for no wrapping */
    u8 unknown_0x78[0x10];
    float gScale;
};

extern "C" {
extern const unsigned char RO_002AA6A1[]; /* the C library's character table, entry 0 first */
void CMovieText_Reset(CMOVIETEXT *, int);
unsigned char CMovieText_ChNext(CMOVIETEXT *);
float DxFromFontCh(void *, int);
}

/* Counts the lines of a text, and breaks a line that gets too wide: the last blank before the overflow, or else the character after it, becomes a newline. */
extern "C" int CMovieText_ClineWrap(CMOVIETEXT *ptext)
{
    float dxLine = 0.0f;
    int cline = 1;
    int ch;
    CMovieText_Reset(ptext, 0);
    s64 newline = '\n'; // steered: 64-bit width keeps the stored newline in a register apart from the compared one; honest best 5
    while ((ch = CMovieText_ChNext(ptext)) != 0) {
        if (ch == '\n') {
            dxLine = 0.0f;
            cline++;
        } else {
            dxLine = dxLine + DxFromFontCh(ptext->pfont, ch) * ptext->gScale;
        }
        if (ptext->dx != 0.0f && ptext->dx < dxLine) {
            unsigned char *pchStart = ptext->pchzStart;
            unsigned char *pch;
            for (pch = ptext->pchCur - 1; pch >= pchStart && *pch != '\n'; pch--) {
                if ((*pch == ' ' || *pch == '\t') && (RO_002AA6A1[pch[1]] & 0x10) == 0) {
                    cline++;
                    dxLine = 0.0f;
                    ptext->pchCur = pch + 1;
                    *pch = newline;
                    break;
                }
            }
            if (dxLine != 0.0f && *ptext->pchCur != 0) {
                *ptext->pchCur = newline;
                cline++;
                dxLine = 0.0f;
            }
        }
    }
    return cline;
}
