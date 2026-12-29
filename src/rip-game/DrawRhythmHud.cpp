// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "ctextbox.h"
#include "rgba.h"
#include "rhythm.h"
#include "sndsystem.h"
#include "screen.h"
#include "cmovietext.h"
#include "gmath.h"

#define RHYTHM_MODES 3
#define BUTTON_ICONS 4
#define TEXT_FLAGS 0xC

/* the glyph text "&2o&.": the control codes around the character at 2 */
struct GLYPHTEXT { char ach[6]; };

/* one of a beat's four button icons: its button, character and place around the beat in glyph sizes */
struct RHYTHMICON { int grfbtn; unsigned char chGlyph; float x; float y; };

/* a colour made from its word, as the text box constructor takes it */
struct RGBAWORD : RGBA {
    RGBAWORD(unsigned int rgba) { *(unsigned int *)this = rgba; }
};

extern "C" {
void CTextBox_SetTextColor(void *ptextbox, void *prgba);
}

/* the text box with its constructor (bevy_camera_cm_screen_px_ps2 and DrawMpegFrame build the same one) */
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
extern float g_rScaleRhythmTextBright; /* the scale of the bright icon */
extern float g_rScaleRhythmTextDim; /* the scale of the dim icons */
extern float g_rScaleRhythmTextBeat; /* the scale of a beat's mark */
extern float g_rScaleRhythmTextCursor; /* the scale of the cursor */
extern char g_achRhythmBeat[]; /* the text of a beat's mark */
extern char g_achRhythmCursor[]; /* the text of the cursor */
extern RHYTHMICON g_arhythmicon[BUTTON_ICONS];
extern float D_002BDBB0;  /* how long before a beat the cursor flies to it */
extern VECTOR g_velRhythmCursorInit; /* the velocity it leaves with */
extern QW D_002BDBD0;     /* the velocity it lands with */
extern SNDSYSTEM g_sndsystem;
void func_001A5ED8(void);
float MarkClockTickRealOnly__FP5CLOCK(SNDSYSTEM *);
CMOVIETEXT *InitMovieText(CMOVIETEXT *, const char *, float);
void CMovieText_Draw(CMOVIETEXT *, CTextBox *, int);
void EvaluateBezierPos__FfffP6VECTORN63(float dtTotal, float dtElapsed, float timeScale, QW pos0, QW velocity0, QW pos1, QW velocity1, QW *pos, QW *velocity, QW *acceleration);
}

/* Draws the rhythm minigame's track: a mark for each beat still to come, the four button icons of a beat that is due (its own button bright), and the
   cursor, which follows a curve from beat to beat */
extern "C" void DrawRhythmHud(RHYTHM *rhythm)
{
    CMOVIETEXT textBeat;
    CMOVIETEXT textCursor;
    func_001A5ED8();
    float musicTime = MarkClockTickRealOnly__FP5CLOCK(&g_sndsystem);
    int mode = rhythm->mode;
    if (mode < RHYTHM_MODES) {
        if (mode > 0) {
            if (rhythm->cbeat != 0) {
                InitMovieText(&textBeat, g_achRhythmBeat, g_rScaleRhythmTextBeat);
                InitMovieText(&textCursor, g_achRhythmCursor, g_rScaleRhythmTextCursor);
                SCREENTEXTBOX textBox(0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, 0xFF808080);
                float dxBright, dyBright, dxDim, dyDim;
                {
                    GLYPHTEXT glyph = RO_002A5018;
                    CMOVIETEXT textBright;
                    InitMovieText(&textBright, glyph.ach, g_rScaleRhythmTextBright);
                    dxBright = CMovieText_Dx(&textBright);
                    dyBright = textBright.lineHeight;
                    CMOVIETEXT textDim;
                    InitMovieText(&textDim, glyph.ach, g_rScaleRhythmTextDim);
                    dxDim = CMovieText_Dx(&textDim);
                    dyDim = textDim.lineHeight;
                }
                float dxBeat = CMovieText_Dx(&textBeat);
                float dyBeat = textBeat.lineHeight;
                float dxCursor = CMovieText_Dx(&textCursor);
                float dyCursor = textCursor.lineHeight;
                for (int beatIndex = 0; beatIndex < rhythm->cbeat; beatIndex++) {
                    RHYTHMBEAT *beat = &rhythm->abeat[beatIndex];
                    if (rhythm->mode == RHYTHM_DEMONSTRATING || beat->hit != 0 || beat->time + rhythm->windowLate < musicTime) {
                        for (unsigned iconIndex = 0; iconIndex < BUTTON_ICONS; iconIndex++) {
                            RHYTHMICON *icon = &g_arhythmicon[iconIndex];
                            float x = beat->pos.x + icon->x * dxDim;
                            float y = beat->pos.y + icon->y * dyDim;
                            unsigned char chGlyph = 'o';
                            float scale = g_rScaleRhythmTextDim;
                            if (icon->grfbtn == beat->grfbtn) {
                                chGlyph = icon->chGlyph;
                                x = x - (dxBright - dxDim) * 0.5f;
                                y = y - (dyBright - dyDim) * 0.5f;
                                scale = g_rScaleRhythmTextBright;
                            }
                            char achGlyph[6] = { '&', '2', chGlyph, '&', '.', 0 };
                            CMOVIETEXT textGlyph;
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
                            rhythm->velCursor = g_velRhythmCursorInit;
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
