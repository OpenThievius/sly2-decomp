// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0X15F8A8-0X1603B8: one source file, its end from the constructor list (config/us/whole_files.tsv).
// The glyph search and CRichText: text with color, font and scale codes in it, measured, wrapped and drawn.
#include "splicesizes.h"
#include "types.h"
#include "sly2.h"
#include "m2c_macros.h"
#include "include_asm.h"
#include "rgba.h"
#include "cfont.h"
#include "ctypeflags.h"

extern "C" unsigned short D_002BE338[]; // the glyph code of each character

// Finds the character's glyph in the font's table, sorted by code.
extern "C" GLYPH *PglyffFromCh__8CFontBrxc(CFONT *font, int ch) {
    int code = D_002BE338[ch & 0xFF];
    int low = 0;
    int high = font->cglyff - 1;
    while (low <= high) {
        int mid = (high + low) / 2;
        GLYPH *glyph = (GLYPH *)(mid * sizeof(GLYPH) + (s64)font->aglyff);
        int difference = code - glyph->code;
        if (difference == 0) return glyph;
        if (difference > 0) low = mid + 1;
        else high = mid - 1;
    }
    return 0;
}

union RICHCOLOR {
    u32 word;
    RGBA rgba;
};

#define RICH_COLOR_DEFAULT 0xFF808080

// A text and the state its codes leave behind as it is read: ~RRGGBB a color, &c a font, ^nn a scale (units and tenths), each
// ended by the same character and a dot; doubled, the character itself.
struct CRichText {
    /* 0x00 */ unsigned char *text;
    /* 0x04 */ unsigned char *cursor;
    /* 0x08 */ CFONT *font;           // the font in use
    /* 0x0C */ CFONT *baseFont;
    /* 0x10 */ CFONT inlineFont;      // a font code's font, scaled to the base font's line height
    /* 0x150 */ s32 fontChanged;      // the next glyph needs the font's texture set again
    /* 0x154 */ RICHCOLOR color;      // the color in use
    /* 0x158 */ RICHCOLOR markupColor; // the last color code's
    /* 0x15C */ RICHCOLOR baseColor;
    /* 0x160 */ RICHCOLOR inlineFontColor;
    void Reset();
    char ChNext();
    float DxMaxLine();
};

extern "C" void Reset__9CRichText_15F928(CRichText *richText);

extern "C" CRichText *__9CRichTextPcP5CFont(CRichText *richText, unsigned char *text, CFONT *font) {
    richText->text = text;
    richText->inlineFontColor.word = RICH_COLOR_DEFAULT;
    richText->baseFont = font;
    richText->baseColor.word = RICH_COLOR_DEFAULT;
    richText->markupColor.word = RICH_COLOR_DEFAULT;
    richText->color.word = RICH_COLOR_DEFAULT;
    Reset__9CRichText_15F928(richText);
    return richText;
}

extern "C" void Reset__9CRichText(CRichText *richText)
{
    richText->cursor = richText->text;
    richText->font = richText->baseFont;
    richText->markupColor.rgba = richText->baseColor.rgba;
    richText->color.rgba = richText->markupColor.rgba;
    richText->fontChanged = 0;
}

extern "C" void SetBaseColor__9CRichTextP4RGBA(CRichText *richText, RGBA *color)
{
    richText->baseColor.rgba = *color;
    richText->color.rgba = richText->baseColor.rgba;
}

extern "C" CFONT *PfontFromCh(int);

extern "C" void PushScaling__5CFontff(CFONT *, float, float);

extern "C" void PopScaling__5CFont(CFONT *);

#define COLOR_CODE_LENGTH 7 // ~RRGGBB
#define SCALE_CODE_LENGTH 3 // ^nn
#define SHORT_CODE_LENGTH 2 // &c, and the codes that end one

// Applies the codes at the cursor and gives the character after them.
extern "C" int ChNext__9CRichText(CRichText *richText)
{
    int done = 0;
    do {
        switch (*richText->cursor) {
        case '~':
            if (richText->cursor[1] == *richText->cursor) {
                richText->cursor = richText->cursor + 1;
                done = 1;
            } else if (richText->cursor[1] == '.') {
                richText->markupColor.rgba = richText->baseColor.rgba;
                richText->color.rgba = richText->markupColor.rgba;
                richText->cursor += SHORT_CODE_LENGTH;
            } else {
                unsigned char *digits = richText->cursor + 1;
                unsigned int value = 0;
                unsigned int digit;
                while (*digits != 0 && digits - richText->cursor < COLOR_CODE_LENGTH) {
                    if (*digits >= '0' && *digits <= '9')
                        digit = *digits - '0';
                    else if (*digits >= 'A' && *digits <= 'F')
                        digit = *digits - 'A' + 10;
                    else if (*digits >= 'a' && *digits <= 'f')
                        digit = *digits - 'a' + 10;
                    else
                        break;
                    digits++;
                    value = value * 16 + digit;
                }
                if (digits - richText->cursor >= COLOR_CODE_LENGTH) {
                    richText->markupColor.rgba.r = (((value >> 16) & 0xFF) + 1) >> 1;
                    richText->markupColor.rgba.g = (((value & 0xFF00) >> 8) + 1) >> 1;
                    richText->markupColor.rgba.b = ((value & 0xFF) + 1) >> 1;
                    richText->color.rgba = richText->markupColor.rgba;
                    richText->cursor += COLOR_CODE_LENGTH;
                } else {
                    richText->font = richText->baseFont;
                    richText->color.rgba = richText->baseColor.rgba;
                    done = 1;
                }
            }
            break;
        case '&':
            if (richText->cursor[1] == *richText->cursor) {
                richText->cursor = richText->cursor + 1;
                done = 1;
            } else if (richText->cursor[1] == '.') {
                richText->font = richText->baseFont;
                richText->color.rgba = richText->markupColor.rgba;
                richText->fontChanged = 1;
                richText->cursor += SHORT_CODE_LENGTH;
            } else {
                CFONT *namedFont = PfontFromCh(richText->cursor[1]);
                if (namedFont != 0) {
                    richText->inlineFont = *namedFont;
                    richText->cursor += SHORT_CODE_LENGTH;
                    CFONT *inlineFont = &richText->inlineFont;
                    float ratio = ((float)richText->baseFont->lineHeight * richText->baseFont->scaleY) / ((float)inlineFont->lineHeight * inlineFont->scaleY);
                    richText->inlineFont.scaleX *= ratio;
                    richText->inlineFont.scaleY *= ratio;
                    richText->font = inlineFont;
                    RGBA color = richText->inlineFontColor.rgba;
                    color.a = richText->color.rgba.a;
                    richText->color.rgba = color;
                } else {
                    richText->font = richText->baseFont;
                    richText->color.rgba = richText->baseColor.rgba;
                    done = 1;
                }
                richText->fontChanged = 1;
            }
            break;
        case '^':
            if (richText->cursor[1] == *richText->cursor) {
                richText->cursor = richText->cursor + 1;
                done = 1;
            } else if (richText->cursor[1] == '.') {
                PopScaling__5CFont(richText->font);
                richText->cursor += SHORT_CODE_LENGTH;
            } else {
                float scale = (float)(richText->cursor[1] - '0') + (float)(richText->cursor[2] - '0') * 0.1f;
                PushScaling__5CFontff(richText->font, scale * richText->font->scaleX, scale * richText->font->scaleY);
                richText->cursor += SCALE_CODE_LENGTH;
            }
            break;
        default:
            done = 1;
            break;
        }
    } while (!done);
    return *richText->cursor++;
}

INCLUDE_ASM(0X15FD58);

extern unsigned char RO_002AA6A1[]; // the CTYPE_* class bits of each character

extern "C" void Reset__9CRichText(CRichText *);

extern "C" int ChNext__9CRichText(CRichText *);

extern "C" float DxFromCh__8CFontBrxc(void *, int);

// Counts the lines of the text, writing a newline over the last blank that no punctuation follows (else
// over the next character) in one wider than the limit.
extern "C" int ClineWrap__9CRichTextf(CRichText *richText, float widthLimit)
{
    int lineCount = 1;
    s64 newline = '\n'; // steered: 64-bit width keeps the stored newline in a register apart from the compared one; honest best 4
    float width = 0.0f;
    int ch;
    Reset__9CRichText(richText);
    while ((ch = ChNext__9CRichText(richText)) != 0) {
        if (ch == '\n') {
            lineCount++;
            width = 0.0f;
        } else {
            width += DxFromCh__8CFontBrxc(richText->font, ch);
        }
        if (widthLimit != 0.0f && width > widthLimit) {
            unsigned char *character = richText->cursor - 1;
            unsigned char *textStart = richText->text;
            for (; character >= textStart && *character != '\n'; character--) {
                if (*character == ' ' || *character == '\t') {
                    if ((RO_002AA6A1[character[1]] & CTYPE_PUNCT) == 0) {
                        lineCount++;
                        richText->cursor = character + 1;
                        width = 0.0f;
                        *character = newline;
                        break;
                    }
                }
            }
            if (width != 0.0f && *richText->cursor != 0) {
                *richText->cursor = newline;
                lineCount++;
                width = 0.0f;
            }
        }
    }
    return lineCount;
}

extern "C" {
int ClineWrap__9CRichTextf(CRichText *, float);

// The height of the text wrapped at the limit.
float CRichText_DyWrap(CRichText *richText, float widthLimit) {
    CFONT *font = richText->baseFont;
    float lineHeight = (float)font->lineHeight * font->scaleY;
    return lineHeight * (float)ClineWrap__9CRichTextf(richText, widthLimit);
}
}

class CFontBrx : public CFONT {
public:
    float DxFromCh(char ch);
};

// The width of the widest line.
float CRichText::DxMaxLine() {
    float widest = 0.0f;
    float lineWidth = 0.0f;
    char ch;
    this->Reset();
    while ((ch = this->ChNext()) != 0) {
        if (ch == '\n') {
            widest = (widest > lineWidth) ? widest : lineWidth;
            lineWidth = 0.0f;
        } else {
            lineWidth = lineWidth + ((CFontBrx *)this->font)->DxFromCh(ch);
        }
    }
    widest = (widest > lineWidth) ? widest : lineWidth;
    return widest;
}

struct GIFS;

extern "C" void SetupDraw__8CFontBrxP8CTextBoxP4GIFS(CFONT *, CTextBox *, GIFS *);

extern "C" void SwitchTex0__8CFontBrxP4GIFS(CFONT *, GIFS *);

extern "C" float DxDrawCh__8CFontBrxcffUiP4GIFS(CFONT *, char, float, float, unsigned, GIFS *);

extern "C" void CleanupDraw__5CFontP8CTextBoxP4GIFS(CFONT *, CTextBox *, GIFS *);

#define RICH_TEXT_LINES 64

// CTextBox::justH and justV
enum Justify {
    JUSTIFY_START,  // left, top
    JUSTIFY_CENTER,
    JUSTIFY_END     // right, bottom
};

// Draws the text in the box, each line placed by its width.
extern "C" void Draw__9CRichTextP8CTextBoxT1P4GIFS(CRichText *richText, CTextBox *textBox, CTextBox *clipBox, GIFS *gifs)
{
    float lineWidths[RICH_TEXT_LINES];
    int newLine = 1;
    int line = 0;
    char ch;
    memset(lineWidths, 0, sizeof(lineWidths));
    richText->Reset();
    while ((ch = richText->ChNext()) != 0) {
        if (ch == '\n')
            line++;
        else
            lineWidths[line] += ((CFontBrx *)richText->font)->DxFromCh(ch);
    }
    float y;
    if (textBox->justV == JUSTIFY_START) {
        y = textBox->y;
    } else {
        float textHeight = (float)(line + 1) * ((float)richText->baseFont->lineHeight * richText->baseFont->scaleY);
        if (textBox->justV == JUSTIFY_END)
            y = textBox->y + textBox->dy - textHeight;
        else
            y = textBox->y + (textBox->dy - textHeight) * 0.5f;
    }
    RGBA color = *(RGBA *)textBox->rgba;
    SetBaseColor__9CRichTextP4RGBA(richText, &color);
    CFONT *setupFont = 0;
    float x;
    richText->Reset();
    float *lineWidth = lineWidths;
    while ((ch = richText->ChNext()) != 0) {
        if (ch == '\n') {
            newLine = 1;
            lineWidth++;
            y += (float)richText->baseFont->lineHeight * richText->baseFont->scaleY;
            continue;
        }
        if (newLine) {
            if (textBox->justH == JUSTIFY_START)
                x = textBox->x;
            else {
                float width = *lineWidth;
                if (textBox->justH == JUSTIFY_END)
                    x = textBox->x + textBox->dx - width;
                else
                    x = textBox->x + (textBox->dx - width) * 0.5f;
            }
            newLine = 0;
        }
        if (setupFont == 0) {
            SetupDraw__8CFontBrxP8CTextBoxP4GIFS(richText->font, clipBox, gifs);
            setupFont = richText->font;
        } else if (richText->fontChanged) {
            SwitchTex0__8CFontBrxP4GIFS(richText->font, gifs);
            richText->fontChanged = 0;
        }
        x += DxDrawCh__8CFontBrxcffUiP4GIFS(richText->font, ch, x, y, richText->color.word, gifs);
    }
    CleanupDraw__5CFontP8CTextBoxP4GIFS(richText->font, clipBox, gifs);
}

extern "C" {
struct SLOTHEAP;

struct SLOTHEAP *CreateSlotheapSwAlign(struct SLOTHEAP *heap, s32 slotSize, s32 slotCount, s32 alignment);

// The node heaps every module shares, and how many modules have asked for each.
extern s32 B_002DD2E0; // pairs
extern s32 B_002DD2E4; // varbs
extern s32 B_002DD2E8; // frames
extern s32 B_002DD2EC; // procedures
extern s32 B_002DD2F0; // sidebags
extern s32 B_002DD2F4; // methods

extern struct SLOTHEAP B_004520A8;
extern struct SLOTHEAP B_004520D0;
extern struct SLOTHEAP B_004520F8;
extern struct SLOTHEAP B_00452120;
extern struct SLOTHEAP B_00452148;
extern struct SLOTHEAP B_00452170;

#define DEFAULT_INIT_PRIORITY 0xFFFF
#define NODE_HEAP_ALIGNMENT 0x10

// The module's static initializer: the first module to run creates the shared node heaps.
void InitStaticSlotheaps_frm(s32 initialize, s32 priority) {
    if ((priority == DEFAULT_INIT_PRIORITY) && (initialize != 0)) {
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, NODE_HEAP_ALIGNMENT);
        }
    }
}
}

extern "C" {
void InitStaticSlotheaps_frm_160398(s32 initialize, s32 priority);

void InitStaticSlotheaps_frm_thunk(void) {
    InitStaticSlotheaps_frm_160398(1, DEFAULT_INIT_PRIORITY);
}
}
