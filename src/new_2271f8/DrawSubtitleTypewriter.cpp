/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "clock.h"
#include "subtitle.h"
#include "cmovietext.h"
struct SNDSYSTEM;
extern "C" {
extern SNDSYSTEM g_sndsystem[];
extern const char RO_STR_002A97F0[];
float FFindLevel(SNDSYSTEM *psnd, int id);
int CountMovieTextCharacters(CMOVIETEXT *);
void TruncateMovieText(CMOVIETEXT *, int);
int FStreamPlaying(SNDSYSTEM *psnd, int id);
float TStream(SNDSYSTEM *psnd);
char *strcat(char *, const char *);
void DrawSubtitleTypewriter(SUBTITLE *sub, CMOVIETEXT *text);
}
void DrawSubtitleTypewriter(SUBTITLE *sub, CMOVIETEXT *text)
{
    if (sub->sid == -1) return;
    float dtText = FFindLevel(g_sndsystem, sub->sid) - 0.5f;
    int cch = CountMovieTextCharacters(text);
    int cchShown;
    if (dtText <= 0.0f || FStreamPlaying(g_sndsystem, sub->sid) == 0) {
        cchShown = cch;
    } else {
        float tStream = TStream(g_sndsystem);
        cchShown = (int)((tStream / dtText) * (float)cch);
    }
    int fCursor;
    if (cchShown < cch) {
        TruncateMovieText(text, cchShown);
        fCursor = 1;
    } else {
        fCursor = (int)(g_2dded0.t * 4.0f) & 1;
    }
    if (fCursor != 0) strcat((char *)text->text, RO_STR_002A97F0);
}
