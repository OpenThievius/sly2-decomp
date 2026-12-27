// SPDX-License-Identifier: GPL-3.0-or-later
#include "gadgetmenu.h"
#include "jt.h"
#include "screen.h"
#include "ctextbox.h"
#include "cmovietext.h"
#include "sw.h"
extern "C" {
void CTextBox_SetTextColor(void *ptextbox, void *prgba);
struct BLOT;
int IsBlotMovieDrawn(BLOT *blot);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct PO;
PO *PpoSwFocusBase(SW *psw);
CMOVIETEXT *InitMovieText(CMOVIETEXT *, const char *, float);
void CMovieText_Draw(CMOVIETEXT *, CTextBox *, int);
extern SW B_003DD490;
extern const char *D_002C3268[];
extern float D_002C3264;
}

/* a colour built from its word, red in the low byte */
struct RGBAWORD : RGBA {
    RGBAWORD(unsigned int word) { *(unsigned int *)this = word; }
};

struct CTextBoxSlot : CTextBox {
    CTextBoxSlot(float xNew, float yNew, float dxNew, float dyNew, unsigned int rgbaText)
    {
        CTextBox_SetPos(this, xNew, yNew);
        CTextBox_SetSize(this, dxNew, dyNew);
        RGBAWORD color(rgbaText);
        CTextBox_SetTextColor(this, &color);
        CTextBox_SetHorizontalJust(this, 0);
        CTextBox_SetVerticalJust(this, 0);
    }
};

extern "C" void GadgetMenu_DrawSlotLabels(GADGETMENU *self)
{
    if (self->pblot == 0 || IsBlotMovieDrawn(self->pblot) == 0)
        return;
    JT *pfocus = (JT *)PpoSwFocusBase(&B_003DD490);
    if (pfocus == 0 || FIsBasicDerivedFrom(pfocus, CID_JT) == 0)
        return;
    for (int ientry = 0; ientry < self->cgme; ientry++) {
        GADGETMENUENTRY *pentry = &self->agme[ientry];
        for (int islot = 0; islot < 3; islot++) {
            if (pentry->id == pfocus->aslot[islot].gadget) {
                CTextBoxSlot textBox(0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, 0xFF808080);
                CMOVIETEXT text;
                InitMovieText(&text, D_002C3268[islot], D_002C3264);
                float xText = pentry->x;
                float yText = pentry->y;
                textBox.y = yText;
                textBox.x = xText;
                textBox.dx = 32.0f;
                textBox.dy = 32.0f;
                CMovieText_Draw(&text, &textBox, 0x13);
                break;
            }
        }
    }
}
