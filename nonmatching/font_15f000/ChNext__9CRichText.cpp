// SPDX-License-Identifier: GPL-3.0-or-later
#include "cfont.h"
#include "rgba.h"
struct Word { RGBA rgba; };
typedef CFONT CFont;
struct CRichText {
    int start; unsigned char *cur; CFont *base; CFont *baseFont;
    CFont font;
    int flag; Word rgbaCur; Word rgbaMarkup; Word rgbaBase; Word rgbaSaved;
};
extern "C" {
CFont *PfontFromCh(int);
void PushScaling__5CFontff(CFont *, float, float);
void PopScaling__5CFont(CFont *);
}
extern "C" int ChNext__9CRichText(CRichText *self)
{
    int done = 0;
    do {
        switch (*self->cur) {
        case '~':
            if (self->cur[1] == *self->cur) {
                self->cur = self->cur + 1;
                done = 1;
            } else if (self->cur[1] == '.') {
                self->rgbaMarkup = self->rgbaBase;
                self->rgbaCur = self->rgbaMarkup;
                self->cur += 2;
            } else {
                unsigned char *pdigit = self->cur + 1;
                unsigned int value = 0;
                unsigned int digit;
                while (*pdigit != 0 && pdigit - self->cur < 7) {
                    char ch = *pdigit;
                    if ((unsigned int)(ch - '0') < 10)
                        digit = (unsigned char)ch - '0';
                    else if ((unsigned int)(ch - 'A') < 6)
                        digit = *pdigit - 'A' + 10;
                    else if ((unsigned int)(ch - 'a') < 6)
                        digit = *pdigit - 'a' + 10;
                    else
                        break;
                    pdigit++;
                    value = value * 16 + digit;
                }
                if (pdigit - self->cur >= 7) {
                    self->rgbaMarkup.rgba.r = (((value >> 16) & 0xFF) + 1) >> 1;
                    self->rgbaMarkup.rgba.g = (((value & 0xFF00) >> 8) + 1) >> 1;
                    self->rgbaMarkup.rgba.b = ((value & 0xFF) + 1) >> 1;
                    self->rgbaCur = self->rgbaMarkup;
                    self->cur += 7;
                } else {
                    self->base = self->baseFont;
                    self->rgbaCur = self->rgbaBase;
                    done = 1;
                }
            }
            break;
        case '&':
            if (self->cur[1] == *self->cur) {
                self->cur = self->cur + 1;
                done = 1;
            } else if (self->cur[1] == '.') {
                self->base = self->baseFont;
                self->rgbaCur = self->rgbaMarkup;
                self->flag = 1;
                self->cur += 2;
            } else {
                CFont *pfont = PfontFromCh(self->cur[1]);
                if (pfont != 0) {
                    self->font = *pfont;
                    self->base = &self->font;
                    self->cur += 2;
                    CFont *pbase = self->base;
                    float ratio = ((float)self->baseFont->lineHeight * self->baseFont->scaleY) / ((float)pbase->lineHeight * pbase->scaleY);
                    self->font.scaleX *= ratio;
                    self->font.scaleY *= ratio;
                    Word saved = self->rgbaSaved;
                    saved.rgba.a = self->rgbaCur.rgba.a;
                    self->rgbaCur = saved;
                    self->flag = 1;
                } else {
                    self->base = self->baseFont;
                    self->rgbaCur = self->rgbaBase;
                    done = 1;
                    self->flag = 1;
                }
            }
            break;
        case '^':
            if (self->cur[1] == *self->cur) {
                self->cur = self->cur + 1;
                done = 1;
            } else if (self->cur[1] == '.') {
                PopScaling__5CFont(self->base);
                self->cur += 2;
            } else {
                float scale = (float)(self->cur[1] - '0') + (float)(self->cur[2] - '0') * 0.1f;
                PushScaling__5CFontff(self->base, scale * self->base->scaleX, scale * self->base->scaleY);
                self->cur += 3;
            }
            break;
        default:
            done = 1;
            break;
        }
    } while (!done);
    return *self->cur++;
}
