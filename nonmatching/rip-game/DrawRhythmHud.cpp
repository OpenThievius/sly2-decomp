#include "sly2.h"
static inline float GMax(float a, float b) { return a >? b; }
struct B8 { char b[6]; };
struct Text { char data[0xA0]; };
struct Icon { int grfbtn; unsigned char chGlyph; char pad[3]; float xIcons; float yIcons; };
struct Beat { float tBeat; int grfbtnKind; char pad8[8]; float x; float y; float z; float w; int fHit; char pad24[0x10]; };
struct RGBA {
    unsigned char r, g, b, a;
    RGBA() {}
    RGBA(unsigned int rgba) { *(unsigned int *)this = rgba; }
};
struct CTextBox;
extern "C" {
void CTextBox_SetPos(CTextBox *, float, float);
void CTextBox_SetSize(CTextBox *, float, float);
void CTextBox_SetTextColor(CTextBox *, RGBA *);
void CTextBox_SetHorizontalJust(CTextBox *, int);
void CTextBox_SetVerticalJust(CTextBox *, int);
}
struct CTextBox {
    float x;
    float y;
    float dx;
    float dy;
    RGBA rgba;
    int jh;
    int jv;
    CTextBox(float xNew, float yNew, float dxNew, float dyNew, unsigned int rgbaText)
    {
        CTextBox_SetPos(this, xNew, yNew);
        CTextBox_SetSize(this, dxNew, dyNew);
        RGBA rgbaColor(rgbaText);
        CTextBox_SetTextColor(this, &rgbaColor);
        CTextBox_SetHorizontalJust(this, 0);
        CTextBox_SetVerticalJust(this, 0);
    }
};
extern "C" {
extern const B8 RO_002A5018;
extern float D_002BDB50;
extern float D_002BDB54;
extern float D_002BDB58;
extern float D_002BDB5C;
extern char D_002BDB60[];
extern char D_002BDB68[];
extern Icon D_002BDB70[4];
extern float D_002BDBB0;
extern QW D_002BDBC0;
extern QW D_002BDBD0;
extern float g_2dded4;
extern char B_003DD040;
void func_001A5ED8(void *);
float MarkClockTickRealOnly__FP5CLOCK(void *);
Text *func_00215AC0(Text *, const char *, float);
float CMovieText_Dx(Text *);
void CMovieText_Draw(Text *, CTextBox *, int);
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, int);
void DrawRhythmHud(char *prhythm)
{
    Text unknown;
    Text cursor;
    func_001A5ED8(prhythm);
    float tMusic = MarkClockTickRealOnly__FP5CLOCK(&B_003DD040);
    int state = *(int *)(prhythm + 0x50);
    if (state < 3) {
        if (state > 0) {
            if (*(int *)(prhythm + 0x60) != 0) {
                func_00215AC0(&unknown, D_002BDB60, D_002BDB58);
                func_00215AC0(&cursor, D_002BDB68, D_002BDB5C);
                CTextBox textBox(0.0f, 0.0f, 640.0f, 492.80002f, 0xFF808080);
                B8 glyph = RO_002A5018;
                Text bright;
                func_00215AC0(&bright, glyph.b, D_002BDB50);
                float dxBright = CMovieText_Dx(&bright);
                float dyBright = *(float *)(bright.data + 0x84);
                Text dim;
                func_00215AC0(&dim, glyph.b, D_002BDB54);
                float dxDim = CMovieText_Dx(&dim);
                float dyDim = *(float *)(dim.data + 0x84);
                float dxUnknown = CMovieText_Dx(&unknown);
                float dyUnknown = *(float *)(unknown.data + 0x84);
                float dxCursor = CMovieText_Dx(&cursor);
                float dyCursor = *(float *)(cursor.data + 0x84);
                for (int ibeat = 0; ibeat < *(int *)(prhythm + 0x60); ibeat++) {
                    Beat *pbeat = (Beat *)(prhythm + 0x70 + ibeat * 0x30);
                    float half = 0.5f;
                    if (*(int *)(prhythm + 0x50) == 1 || pbeat->fHit != 0 || pbeat->tBeat + *(float *)(prhythm + 0x5C) < tMusic) {
                        for (unsigned iicon = 0; iicon < 4; iicon++) {
                            Icon *picon = &D_002BDB70[iicon];
                            float x = pbeat->x + picon->xIcons * dxDim;
                            float y = pbeat->y + picon->yIcons * dyDim;
                            unsigned char chGlyph = 'o';
                            float gScale = D_002BDB54;
                            if (picon->grfbtn == pbeat->grfbtnKind) {
                                chGlyph = picon->chGlyph;
                                x = x - (dxBright - dxDim) * 0.5f;
                                y = y - (dyBright - dyDim) * 0.5f;
                                gScale = D_002BDB50;
                            }
                            glyph.b[0] = '&';
                            glyph.b[1] = '2';
                            glyph.b[2] = chGlyph;
                            glyph.b[3] = '&';
                            glyph.b[4] = '.';
                            glyph.b[5] = 0;
                            func_00215AC0(&bright, glyph.b, gScale);
                            textBox.x = x;
                            textBox.y = y;
                            CMovieText_Draw(&bright, &textBox, 0xC);
                        }
                    } else {
                        textBox.x = pbeat->x - dxUnknown * half;
                        textBox.y = pbeat->y - dyUnknown;
                        CMovieText_Draw(&unknown, &textBox, 0xC);
                    }
                }
                int ibeatCursor = *(int *)(prhythm + 0x194);
                if (ibeatCursor < *(int *)(prhythm + 0x60)) {
                    Beat *pbeatCursor = (Beat *)(prhythm + 0x70 + ibeatCursor * 0x30);
                    switch (*(int *)(prhythm + 0x190)) {
                    case 0:
                        if (pbeatCursor->tBeat - tMusic < D_002BDBB0) {
                            *(QW *)(prhythm + 0x1B0) = D_002BDBC0;
                            *(int *)(prhythm + 0x190) = 1;
                        }
                        break;
                    case 1:
                        if (pbeatCursor->tBeat < tMusic) {
                            *(int *)(prhythm + 0x190) = 0;
                            *(int *)(prhythm + 0x194) = ibeatCursor + 1;
                        }
                        break;
                    }
                    if (*(int *)(prhythm + 0x190) == 1) {
                        float tDuration = GMax(pbeatCursor->tBeat - tMusic, g_2dded4);
                        EvaluateBezierPos__FfffP6VECTORN63(tDuration, g_2dded4, 1.0f, *(QW *)(prhythm + 0x1A0), *(QW *)(prhythm + 0x1B0), *(QW *)&pbeatCursor->x, D_002BDBD0, (QW *)(prhythm + 0x1A0), (QW *)(prhythm + 0x1B0), 0);
                    }
                }
                textBox.y = ((*(float *)(prhythm + 0x1A4) - dyDim * 3.0f) - dyCursor) - 7.0f;
                textBox.x = *(float *)(prhythm + 0x1A0) - dxCursor * 0.5f;
                CMovieText_Draw(&cursor, &textBox, 0xC);
            }
        }
    }
}
}
