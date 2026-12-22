// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "ctextbox.h"
#include "rgba.h"
#include "rhythm.h"
#include "sndsystem.h"

/* the glyph text "&2o&.": the control codes around the character at 2 */
struct GLYPHTEXT { char ach[6]; };

/* a movie text (CMovieText): the last line's height at 0x84 */
struct MOVIETEXT_152C58 {
    u8 unknown_0x0[0x84];
    float dy;
    u8 unknown_0x88[0x18];
};

/* one of a beat's four button icons: its button, character and place around the beat in glyph sizes */
struct RHYTHMICON { int grfbtn; unsigned char chGlyph; float x; float y; };

/* a colour made from its word, as the text box constructor takes it */
struct RGBAWORD : RGBA {
    RGBAWORD(unsigned int rgba) { *(unsigned int *)this = rgba; }
};

extern "C" {
void CTextBox_SetPos(CTextBox *, float, float);
void CTextBox_SetSize(CTextBox *, float, float);
void CTextBox_SetTextColor(CTextBox *, RGBA *);
void CTextBox_SetHorizontalJust(CTextBox *, int);
void CTextBox_SetVerticalJust(CTextBox *, int);
}

/* the text box with its constructor (the same one is inlined in bevy_camera_cm_screen_px_ps2 and DrawMpegFrame) */
struct SCREENTEXTBOX : CTextBox {
    SCREENTEXTBOX(float xNew, float yNew, float dxNew, float dyNew, unsigned int rgbaText)
    {
        CTextBox_SetPos(this, xNew, yNew);
        CTextBox_SetSize(this, dxNew, dyNew);
        RGBAWORD rgbaColor(rgbaText);
        CTextBox_SetTextColor(this, &rgbaColor);
        CTextBox_SetHorizontalJust(this, 0);
        CTextBox_SetVerticalJust(this, 0);
    }
};

extern "C" {
extern const GLYPHTEXT RO_002A5018;
extern float D_002BDB50;
extern float D_002BDB54;
extern float D_002BDB58;
extern float D_002BDB5C;
extern char D_002BDB60[];
extern char D_002BDB68[];
extern RHYTHMICON D_002BDB70[4];
extern float D_002BDBB0;
extern VECTOR D_002BDBC0;
extern QW D_002BDBD0;
extern SNDSYSTEM B_003DD040;
void func_001A5ED8(void);
float MarkClockTickRealOnly__FP5CLOCK(SNDSYSTEM *);
MOVIETEXT_152C58 *func_00215AC0(MOVIETEXT_152C58 *, const char *, float);
float CMovieText_Dx(MOVIETEXT_152C58 *);
void CMovieText_Draw(MOVIETEXT_152C58 *, CTextBox *, int);
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, void *);
}

static inline float GMax(float a, float b)
{
    return a >? b;
}

/* the rhythm minigame's track: a mark for each beat still to come, the four button icons of a beat that is due (its own button bright), and the
   cursor, which follows a curve from beat to beat */
extern "C" void DrawRhythmHud(RHYTHM *prhythm)
{
    MOVIETEXT_152C58 textBeat;
    MOVIETEXT_152C58 textCursor;
    func_001A5ED8();
    float tMusic = MarkClockTickRealOnly__FP5CLOCK(&B_003DD040);
    int mode = prhythm->mode;
    if (mode < 3) {
        if (mode > 0) {
            if (prhythm->cbeat != 0) {
                func_00215AC0(&textBeat, D_002BDB60, D_002BDB58);
                func_00215AC0(&textCursor, D_002BDB68, D_002BDB5C);
                SCREENTEXTBOX textBox(0.0f, 0.0f, 640.0f, 492.80002f, 0xFF808080);
                float dxBright, dyBright, dxDim, dyDim;
                {
                    GLYPHTEXT glyph = RO_002A5018;
                    MOVIETEXT_152C58 textBright;
                    func_00215AC0(&textBright, glyph.ach, D_002BDB50);
                    dxBright = CMovieText_Dx(&textBright);
                    dyBright = textBright.dy;
                    MOVIETEXT_152C58 textDim;
                    func_00215AC0(&textDim, glyph.ach, D_002BDB54);
                    dxDim = CMovieText_Dx(&textDim);
                    dyDim = textDim.dy;
                }
                float dxBeat = CMovieText_Dx(&textBeat);
                float dyBeat = textBeat.dy;
                float dxCursor = CMovieText_Dx(&textCursor);
                float dyCursor = textCursor.dy;
                for (int ibeat = 0; ibeat < prhythm->cbeat; ibeat++) {
                    RHYTHMBEAT *pbeat = &prhythm->abeat[ibeat];
                    if (prhythm->mode == 1 || pbeat->hit != 0 || pbeat->time + prhythm->windowLate < tMusic) {
                        for (unsigned iicon = 0; iicon < 4; iicon++) {
                            RHYTHMICON *picon = &D_002BDB70[iicon];
                            float x = pbeat->pos.x + picon->x * dxDim;
                            float y = pbeat->pos.y + picon->y * dyDim;
                            unsigned char chGlyph = 'o';
                            float scale = D_002BDB54;
                            if (picon->grfbtn == pbeat->grfbtn) {
                                chGlyph = picon->chGlyph;
                                x = x - (dxBright - dxDim) * 0.5f;
                                y = y - (dyBright - dyDim) * 0.5f;
                                scale = D_002BDB50;
                            }
                            char achGlyph[6] = { '&', '2', chGlyph, '&', '.', 0 };
                            MOVIETEXT_152C58 textGlyph;
                            func_00215AC0(&textGlyph, achGlyph, scale);
                            textBox.x = x;
                            textBox.y = y;
                            CMovieText_Draw(&textGlyph, &textBox, 0xC);
                        }
                    } else {
                        textBox.x = pbeat->pos.x - dxBeat * 0.5f;
                        textBox.y = pbeat->pos.y - dyBeat;
                        CMovieText_Draw(&textBeat, &textBox, 0xC);
                    }
                }
                int ibeatCursor = prhythm->cursorBeat;
                if (ibeatCursor < prhythm->cbeat) {
                    RHYTHMBEAT *pbeatCursor = &prhythm->abeat[ibeatCursor];
                    switch (prhythm->cursorState) {
                    case 0:
                        if (pbeatCursor->time - tMusic < D_002BDBB0) {
                            prhythm->velCursor = D_002BDBC0;
                            prhythm->cursorState = 1;
                        }
                        break;
                    case 1:
                        if (pbeatCursor->time < tMusic) {
                            prhythm->cursorState = 0;
                            prhythm->cursorBeat = ibeatCursor + 1;
                        }
                        break;
                    }
                    if (prhythm->cursorState == 1) {
                        float dtBeat = GMax(pbeatCursor->time - tMusic, g_2dded0.dt);
                        EvaluateBezierPos__FfffP6VECTORN63(dtBeat, g_2dded0.dt, 1.0f, *(QW *)&prhythm->posCursor, *(QW *)&prhythm->velCursor, *(QW *)&pbeatCursor->pos,
                                                           D_002BDBD0, (QW *)&prhythm->posCursor, (QW *)&prhythm->velCursor, 0);
                    }
                }
                textBox.y = ((prhythm->posCursor.y - dyDim * 3.0f) - dyCursor) - 7.0f;
                textBox.x = prhythm->posCursor.x - dxCursor * 0.5f;
                CMovieText_Draw(&textCursor, &textBox, 0xC);
            }
        }
    }
}
