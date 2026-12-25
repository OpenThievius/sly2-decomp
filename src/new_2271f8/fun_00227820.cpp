/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "clock.h"
struct SUBTITLE { int sid; };
struct CMovieText { char *text; };
extern "C" {
extern char B_003DD040[];
extern const char RO_STR_002A97F0[];
float FFindLevel(void *, int);
int CountMovieTextCharacters(CMovieText *);
void TruncateMovieText(CMovieText *, int);
int FStreamPlaying(void *, int);
float TStream(void *);
char *strcat(char *, const char *);
void func_00227820(SUBTITLE *sub, CMovieText *text);
}
void func_00227820(SUBTITLE *sub, CMovieText *text)
{
    if (sub->sid == -1) return;
    float dt = FFindLevel(B_003DD040, sub->sid) - 0.5f;
    int cch = CountMovieTextCharacters(text);
    int show;
    if (dt <= 0.0f || FStreamPlaying(B_003DD040, sub->sid) == 0) {
        show = cch;
    } else {
        float t = TStream(B_003DD040);
        show = (int)((t / dt) * (float)cch);
    }
    int append;
    if (show < cch) {
        TruncateMovieText(text, show);
        append = 1;
    } else {
        append = (int)(g_2dded0.t * 4.0f) & 1;
    }
    if (append != 0) strcat(text->text, RO_STR_002A97F0);
}
