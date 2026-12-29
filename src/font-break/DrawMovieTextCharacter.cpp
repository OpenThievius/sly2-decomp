// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "sw.h"
#include "rgba.h"
#include "cmovietext.h"
#include "hudlabel.h"
#include "dyntext.h"
#include "fbsprite.h"
#include "shapecharacter.h"
float GModPositive(float value, float modulus);
struct TEXT8 { s64 v; };
extern "C" {
extern SW g_sw;
extern DYNTEXT g_adyntext[];
extern const TEXT8 RO_002A8B80;
extern char RO_002A8B88[];
extern HUDLABEL g_hudlabel;
extern SUBTITLE g_subtitle;
extern RGBA B_004435F4;
extern float g_dtMovieTextFadeIn;
char *PchzStringFromId(SW *psw, int id);
char *strcpy(char *destination, const char *source);
char *strcat(char *destination, const char *source);
CMOVIETEXT *InitCharacterMovieText(CMOVIETEXT *, char *, TEXTCHARACTER *, SHAPEPARAM);
int CMovieText_ClineWrap(CMOVIETEXT *);
void DrawSubtitleTypewriter(SUBTITLE *sub, CMOVIETEXT *text);
void RewindMovieText(CMOVIETEXT *, u8 *);
unsigned char ReadMovieTextChar(CMOVIETEXT *text);
void SetMovieTextBaseColor(CMOVIETEXT *text, const RGBA *color);
void CMovieText_DrawAffine(CMOVIETEXT *, AFFINE2D *, SHAPEPARAM *);

void SetHudLabelState(HUDLABEL *, int);
}
static inline float GMax(float a, float b) { return a > b ? a : b; }
extern "C" void DrawMovieTextCharacter(TEXTCHARACTER *pchar, AFFINE2D *pxf, SHAPEPARAM *pparam)
{
    char str[0x400];
    CMOVIETEXT text;
    if (g_sw.pfont == 0) return;
    str[0] = 0;
    if (pchar->kind == 1) {
        unsigned index;
        for (index = 0; index < CDYNTEXT; index++) {
            if (g_adyntext[index].id == pchar->id) break;
        }
        if (index >= CDYNTEXT)
            *(TEXT8 *)str = RO_002A8B80;
        else
            g_adyntext[index].pfnFormat(str, g_adyntext[index].arg, pchar->field_0x8);
    } else if (pchar->kind == 0) {
        strcpy(str, PchzStringFromId(&g_sw, pchar->id));
    }
    if (pchar->kind == 1) {
        if (pchar->id == 0x2EF) {
            InitCharacterMovieText(&text, str, pchar, *pparam);
            CMovieText_ClineWrap(&text);
            DrawSubtitleTypewriter(&g_subtitle, &text);
            RewindMovieText(&text, 0);
            int lines = 1;
            int ch;
            while ((ch = ReadMovieTextChar(&text)) != 0) {
                if (ch == '\n') lines++;
            }
            int maxLines = (int)(pchar->height / pchar->lineHeight);
            unsigned char *pch = (unsigned char *)text.text;
            while (maxLines < lines && *pch) {
                while (*pch && *pch != '\n') pch++;
                lines--;
                if (*pch) pch++;
            }
            RewindMovieText(&text, pch);
            RGBA color = B_004435F4;
            SetMovieTextBaseColor(&text, &color);
            CMovieText_DrawAffine(&text, pxf, pparam);
            return;
        }
        if (pchar->id == 0x2F1 && g_hudlabel.state == 2) {
            char marquee[0x810];
            InitCharacterMovieText(&text, str, pchar, *pparam);
            strcpy(marquee, RO_002A8B88);
            RewindMovieText(&text, (u8 *)marquee);
            float scale = pxf->a;
            float gap = CMovieText_Dx(&text) * scale;
            strcat(marquee, str);
            RewindMovieText(&text, (u8 *)marquee);
            float span = CMovieText_Dx(&text) * scale;
            strcat(marquee, RO_002A8B88);
            strcat(marquee, str);
            strcat(marquee, RO_002A8B88);
            float elapsed = g_2dded0.t - g_hudlabel.tState;
            if (elapsed < g_dtMovieTextFadeIn) {
                pparam->cutoff *= elapsed / g_dtMovieTextFadeIn;
            } else {
                elapsed -= g_dtMovieTextFadeIn;
                float period = span * 0.01f;
                float phase = GModPositive(elapsed, period);
                if (g_hudlabel.tHold >= 0.0f) {
                    float over = span - pchar->width * scale;
                    float end = (span + GMax(over, 0.0f) + gap) * 0.01f;
                    end = GMax(end, g_hudlabel.tHold);
                    if (end <= elapsed) SetHudLabelState(&g_hudlabel, HUDLABEL_STATE_Leaving);
                }
                pxf->e -= phase / period * span;
            }
            CMovieText_DrawAffine(&text, pxf, pparam);
            return;
        }
    }
    InitCharacterMovieText(&text, str, pchar, *pparam);
    CMovieText_ClineWrap(&text);
    CMovieText_DrawAffine(&text, pxf, pparam);
}
