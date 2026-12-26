// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "ctextbox.h"
#include "rgba.h"
#include "rhythm.h"
#include "sndsystem.h"
#include "screen.h"

#define RHYTHM_DEMONSTRATING 1
#define RHYTHM_MODES 3
#define BUTTON_ICONS 4
/* RHYTHM::cursorState */
#define CURSOR_WAITING 0
#define CURSOR_FLYING 1
#define TEXT_FLAGS 0xC

/* the glyph text "&2o&.": the control codes around the character at 2 */
struct GLYPHTEXT { char ach[6]; };

/* a movie text (CMovieText): the last line's height at 0x84 */
struct MOVIETEXT {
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
extern float D_002BDB50; /* the scale of the bright icon */
extern float D_002BDB54; /* the scale of the dim icons */
extern float D_002BDB58; /* the scale of a beat's mark */
extern float D_002BDB5C; /* the scale of the cursor */
extern char D_002BDB60[]; /* the text of a beat's mark */
extern char D_002BDB68[]; /* the text of the cursor */
extern RHYTHMICON D_002BDB70[BUTTON_ICONS];
extern float D_002BDBB0;  /* how long before a beat the cursor flies to it */
extern VECTOR D_002BDBC0; /* the velocity it leaves with */
extern QW D_002BDBD0;     /* the velocity it lands with */
extern SNDSYSTEM B_003DD040;
void func_001A5ED8(void);
float MarkClockTickRealOnly__FP5CLOCK(SNDSYSTEM *);
MOVIETEXT *InitMovieText(MOVIETEXT *, const char *, float);
float CMovieText_Dx(MOVIETEXT *);
void CMovieText_Draw(MOVIETEXT *, CTextBox *, int);
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, void *);
}

static inline float GMax(float first, float second)
{
    return first >? second;
}

/* Draws the rhythm minigame's track: a mark for each beat still to come, the four button icons of a beat that is due (its own button bright), and the
   cursor, which follows a curve from beat to beat */
extern "C" void DrawRhythmHud(RHYTHM *rhythm)
{
    MOVIETEXT textBeat;
    MOVIETEXT textCursor;
    func_001A5ED8();
    float musicTime = MarkClockTickRealOnly__FP5CLOCK(&B_003DD040);
    int mode = rhythm->mode;
    if (mode < RHYTHM_MODES) {
        if (mode > 0) {
            if (rhythm->cbeat != 0) {
                InitMovieText(&textBeat, D_002BDB60, D_002BDB58);
                InitMovieText(&textCursor, D_002BDB68, D_002BDB5C);
                SCREENTEXTBOX textBox(0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, 0xFF808080);
                float dxBright, dyBright, dxDim, dyDim;
                {
                    GLYPHTEXT glyph = RO_002A5018;
                    MOVIETEXT textBright;
                    InitMovieText(&textBright, glyph.ach, D_002BDB50);
                    dxBright = CMovieText_Dx(&textBright);
                    dyBright = textBright.dy;
                    MOVIETEXT textDim;
                    InitMovieText(&textDim, glyph.ach, D_002BDB54);
                    dxDim = CMovieText_Dx(&textDim);
                    dyDim = textDim.dy;
                }
                float dxBeat = CMovieText_Dx(&textBeat);
                float dyBeat = textBeat.dy;
                float dxCursor = CMovieText_Dx(&textCursor);
                float dyCursor = textCursor.dy;
                for (int beatIndex = 0; beatIndex < rhythm->cbeat; beatIndex++) {
                    RHYTHMBEAT *beat = &rhythm->abeat[beatIndex];
                    if (rhythm->mode == RHYTHM_DEMONSTRATING || beat->hit != 0 || beat->time + rhythm->windowLate < musicTime) {
                        for (unsigned iconIndex = 0; iconIndex < BUTTON_ICONS; iconIndex++) {
                            RHYTHMICON *icon = &D_002BDB70[iconIndex];
                            float x = beat->pos.x + icon->x * dxDim;
                            float y = beat->pos.y + icon->y * dyDim;
                            unsigned char chGlyph = 'o';
                            float scale = D_002BDB54;
                            if (icon->grfbtn == beat->grfbtn) {
                                chGlyph = icon->chGlyph;
                                x = x - (dxBright - dxDim) * 0.5f;
                                y = y - (dyBright - dyDim) * 0.5f;
                                scale = D_002BDB50;
                            }
                            char achGlyph[6] = { '&', '2', chGlyph, '&', '.', 0 };
                            MOVIETEXT textGlyph;
                            InitMovieText(&textGlyph, achGlyph, scale);
                            textBox.x = x;
                            textBox.y = y;
                            CMovieText_Draw(&textGlyph, &textBox, TEXT_FLAGS);
                        }
                    } else {
                        textBox.x = beat->pos.x - dxBeat * 0.5f;
                        textBox.y = beat->pos.y - dyBeat;
                        CMovieText_Draw(&textBeat, &textBox, TEXT_FLAGS);
                    }
                }
                int cursorBeatIndex = rhythm->cursorBeat;
                if (cursorBeatIndex < rhythm->cbeat) {
                    RHYTHMBEAT *cursorBeat = &rhythm->abeat[cursorBeatIndex];
                    switch (rhythm->cursorState) {
                    case CURSOR_WAITING:
                        if (cursorBeat->time - musicTime < D_002BDBB0) {
                            rhythm->velCursor = D_002BDBC0;
                            rhythm->cursorState = CURSOR_FLYING;
                        }
                        break;
                    case CURSOR_FLYING:
                        if (cursorBeat->time < musicTime) {
                            rhythm->cursorState = CURSOR_WAITING;
                            rhythm->cursorBeat = cursorBeatIndex + 1;
                        }
                        break;
                    }
                    if (rhythm->cursorState == CURSOR_FLYING) {
                        float dtBeat = GMax(cursorBeat->time - musicTime, g_2dded0.dt);
                        EvaluateBezierPos__FfffP6VECTORN63(dtBeat, g_2dded0.dt, 1.0f, *(QW *)&rhythm->posCursor, *(QW *)&rhythm->velCursor, *(QW *)&cursorBeat->pos,
                                                           D_002BDBD0, (QW *)&rhythm->posCursor, (QW *)&rhythm->velCursor, 0);
                    }
                }
                textBox.y = ((rhythm->posCursor.y - dyDim * 3.0f) - dyCursor) - 7.0f;
                textBox.x = rhythm->posCursor.x - dxCursor * 0.5f;
                CMovieText_Draw(&textCursor, &textBox, TEXT_FLAGS);
            }
        }
    }
}
