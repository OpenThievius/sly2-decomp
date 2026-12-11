struct Word { unsigned char b[4]; };
struct CFont { char pad0[0xC]; int height; float sx; float sy; char pad[0x140 - 0x18]; } __attribute__((aligned(16)));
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
                    self->rgbaMarkup.b[0] = (((value >> 16) & 0xFF) + 1) >> 1;
                    self->rgbaMarkup.b[1] = (((value & 0xFF00) >> 8) + 1) >> 1;
                    self->rgbaMarkup.b[2] = ((value & 0xFF) + 1) >> 1;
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
                    float ratio = ((float)self->baseFont->height * self->baseFont->sy) / ((float)pbase->height * pbase->sy);
                    self->font.sx *= ratio;
                    self->font.sy *= ratio;
                    Word saved = self->rgbaSaved;
                    saved.b[3] = self->rgbaCur.b[3];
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
                PushScaling__5CFontff(self->base, scale * self->base->sx, scale * self->base->sy);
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
